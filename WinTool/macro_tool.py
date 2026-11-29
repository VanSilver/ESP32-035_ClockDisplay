import tkinter as tk
from tkinter import filedialog, messagebox, ttk
import serial
import serial.tools.list_ports
import os
import time
import threading
import asyncio
from bleak import BleakScanner, BleakClient

# Default Nordic UART Service (NUS) UUIDs for BLE transfer
UART_SERVICE_UUID = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
UART_RX_CHAR_UUID = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
UART_TX_CHAR_UUID = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

class MacroTool:
    def __init__(self, root):
        self.root = root
        self.root.title("ESP32 Macro Keypad Manager")
        self.root.geometry("600x350")
        
        # Connection Mode
        self.conn_mode = tk.StringVar(value="UART")
        tk.Label(root, text="Connection Mode:").grid(row=0, column=0, padx=10, pady=10, sticky="e")
        f_mode = tk.Frame(root)
        f_mode.grid(row=0, column=1, sticky="w")
        tk.Radiobutton(f_mode, text="UART (USB/COM)", variable=self.conn_mode, value="UART", command=self.on_mode_change).pack(side=tk.LEFT)
        tk.Radiobutton(f_mode, text="Bluetooth (BLE)", variable=self.conn_mode, value="BLE", command=self.on_mode_change).pack(side=tk.LEFT)
        
        # Device Selection
        self.lbl_device = tk.Label(root, text="Select COM Port:")
        self.lbl_device.grid(row=1, column=0, padx=10, pady=5, sticky="e")
        self.cb_devices = ttk.Combobox(root, width=40)
        self.cb_devices.grid(row=1, column=1, padx=5, pady=5, sticky="w")
        self.btn_refresh = tk.Button(root, text="Refresh", command=self.refresh_devices, width=10)
        self.btn_refresh.grid(row=1, column=2, padx=5, pady=5)
        
        # File/Icon Upload
        tk.Label(root, text="File to Upload:").grid(row=2, column=0, padx=10, pady=15, sticky="e")
        self.entry_file = tk.Entry(root, width=43)
        self.entry_file.grid(row=2, column=1, padx=5, pady=15, sticky="w")
        tk.Button(root, text="Browse", command=self.browse_file, width=10).grid(row=2, column=2, padx=5, pady=15)
        
        tk.Label(root, text="Target Name on ESP32:\n(e.g. /btn_calc.jpg)").grid(row=3, column=0, padx=10, pady=5, sticky="e")
        self.entry_target = tk.Entry(root, width=43)
        self.entry_target.grid(row=3, column=1, padx=5, pady=5, sticky="w")
        self.entry_target.insert(0, "/btn_calc.jpg")
        
        self.btn_upload = tk.Button(root, text="Upload to ESP32", command=self.start_upload, bg="#0078D7", fg="white", font=("Arial", 11, "bold"))
        self.btn_upload.grid(row=4, column=1, pady=25)
        
        self.status = tk.StringVar()
        self.status.set("Ready")
        tk.Label(root, textvariable=self.status, fg="blue", font=("Arial", 10)).grid(row=5, column=0, columnspan=3, pady=5)
        
        self.ble_devices = {}
        self.refresh_devices()

    def on_mode_change(self):
        mode = self.conn_mode.get()
        self.cb_devices.set('')
        self.cb_devices['values'] = []
        if mode == "UART":
            self.lbl_device.config(text="Select COM Port:")
            self.btn_refresh.config(text="Refresh")
            self.refresh_devices()
        else:
            self.lbl_device.config(text="Select BLE Device:")
            self.btn_refresh.config(text="Scan BLE")

    def refresh_devices(self):
        mode = self.conn_mode.get()
        if mode == "UART":
            ports = serial.tools.list_ports.comports()
            self.cb_devices['values'] = [p.device for p in ports]
            if ports:
                self.cb_devices.current(0)
        else:
            self.btn_refresh.config(state="disabled")
            self.status.set("Scanning for BLE devices...")
            threading.Thread(target=self.scan_ble, daemon=True).start()
            
    def scan_ble(self):
        loop = asyncio.new_event_loop()
        asyncio.set_event_loop(loop)
        try:
            devices = loop.run_until_complete(BleakScanner.discover(timeout=5.0))
            self.ble_devices = {f"{d.name} ({d.address})": d for d in devices if d.name}
            def update_ui():
                self.cb_devices['values'] = list(self.ble_devices.keys())
                if self.ble_devices:
                    self.cb_devices.current(0)
                self.status.set("BLE Scan complete")
                self.btn_refresh.config(state="normal")
            self.root.after(0, update_ui)
        except Exception as e:
            self.root.after(0, lambda: self.status.set(f"Scan failed: {str(e)}"))
            self.root.after(0, lambda: self.btn_refresh.config(state="normal"))

    def browse_file(self):
        filename = filedialog.askopenfilename(filetypes=[("All Files", "*.*"), ("JPEG files", "*.jpg *.jpeg"), ("Text files", "*.txt *.json")])
        if filename:
            self.entry_file.delete(0, tk.END)
            self.entry_file.insert(0, filename)
            
    def start_upload(self):
        device_str = self.cb_devices.get()
        filepath = self.entry_file.get()
        target = self.entry_target.get()
        mode = self.conn_mode.get()
        
        if not device_str or not filepath or not target:
            messagebox.showerror("Error", "Please fill all fields")
            return
            
        if not os.path.exists(filepath):
            messagebox.showerror("Error", "File does not exist")
            return
            
        self.btn_upload.config(state="disabled")
        
        if mode == "UART":
            threading.Thread(target=self.upload_file_thread_uart, args=(device_str, filepath, target), daemon=True).start()
        else:
            device = self.ble_devices.get(device_str)
            if not device:
                messagebox.showerror("Error", "Invalid BLE device selected")
                self.btn_upload.config(state="normal")
                return
            threading.Thread(target=self.upload_file_thread_ble, args=(device, filepath, target), daemon=True).start()

    # ------------- UART PROTOCOL -------------
    def upload_file_thread_uart(self, port, filepath, target):
        try:
            filesize = os.path.getsize(filepath)
            self.root.after(0, lambda: self.status.set(f"Connecting to {port}..."))
            
            with serial.Serial(port, 115200, timeout=1) as ser:
                ser.read_all()
                cmd = f"UPLOAD|{target}|{filesize}\n"
                ser.write(cmd.encode('ascii'))
                ser.flush()
                
                if not self.wait_for_ack_uart(ser, "ACK_READY", 4):
                    raise Exception("ESP32 did not respond with ACK_READY. Ensure ESP32 is ready.")
                
                self.root.after(0, lambda: self.status.set("Uploading via UART..."))
                
                with open(filepath, 'rb') as f:
                    sent = 0
                    while sent < filesize:
                        chunk = f.read(128)
                        chunk_len = len(chunk)
                        
                        ser.write(f"CHUNK|{chunk_len}\n".encode('ascii'))
                        ser.flush()
                        
                        if not self.wait_for_ack_uart(ser, "ACK_CHUNK_READY", 2):
                            raise Exception("Timeout waiting for ACK_CHUNK_READY")
                            
                        ser.write(chunk)
                        ser.flush()
                        
                        if not self.wait_for_ack_uart(ser, "ACK_CHUNK_OK", 2):
                            raise Exception("Timeout waiting for ACK_CHUNK_OK")
                            
                        sent += chunk_len
                        pct = int(sent*100/filesize)
                        self.root.after(0, lambda p=pct: self.status.set(f"Uploading... {p}%"))
                
                ser.write(b"END\n")
                ser.flush()
                self.wait_for_ack_uart(ser, "ACK_DONE", 2)
                        
                self.root.after(0, lambda: self.status.set("Upload Complete!"))
                self.root.after(0, lambda: messagebox.showinfo("Success", "File uploaded successfully!"))
                
        except Exception as e:
            self.root.after(0, lambda err=str(e): messagebox.showerror("UART Error", err))
            self.root.after(0, lambda: self.status.set("Error occurred"))
        finally:
            self.root.after(0, lambda: self.btn_upload.config(state="normal"))

    def wait_for_ack_uart(self, ser, expected, timeout):
        start = time.time()
        while time.time() - start < timeout:
            resp = ser.readline().decode('ascii', errors='ignore').strip()
            if expected in resp:
                return True
        return False

    # ------------- BLE PROTOCOL -------------
    def upload_file_thread_ble(self, device, filepath, target):
        loop = asyncio.new_event_loop()
        asyncio.set_event_loop(loop)
        try:
            loop.run_until_complete(self.async_upload_ble(device, filepath, target))
        except Exception as e:
            self.root.after(0, lambda err=str(e): messagebox.showerror("BLE Error", err))
            self.root.after(0, lambda: self.status.set("BLE Error occurred"))
        finally:
            self.root.after(0, lambda: self.btn_upload.config(state="normal"))

    async def async_upload_ble(self, device, filepath, target):
        filesize = os.path.getsize(filepath)
        self.root.after(0, lambda: self.status.set(f"Connecting to {device.name}..."))
        
        rx_queue = asyncio.Queue()
        
        def notification_handler(sender, data):
            msg = data.decode('ascii', errors='ignore').strip()
            if msg:
                asyncio.get_event_loop().call_soon_threadsafe(rx_queue.put_nowait, msg)
                
        async with BleakClient(device) as client:
            await client.start_notify(UART_TX_CHAR_UUID, notification_handler)
            
            cmd = f"UPLOAD|{target}|{filesize}\n".encode('ascii')
            await client.write_gatt_char(UART_RX_CHAR_UUID, cmd)
            
            try:
                resp = await asyncio.wait_for(rx_queue.get(), timeout=5.0)
                if "ACK_READY" not in resp:
                    raise Exception(f"Expected ACK_READY, got: {resp}")
            except asyncio.TimeoutError:
                raise Exception("Timeout waiting for ACK_READY")
            
            self.root.after(0, lambda: self.status.set("Uploading via BLE..."))
            
            with open(filepath, 'rb') as f:
                sent = 0
                while sent < filesize:
                    chunk = f.read(64) # Use 64-byte chunks for BLE
                    chunk_len = len(chunk)
                    
                    cmd_chunk = f"CHUNK|{chunk_len}\n".encode('ascii')
                    await client.write_gatt_char(UART_RX_CHAR_UUID, cmd_chunk)
                    
                    try:
                        resp = await asyncio.wait_for(rx_queue.get(), timeout=3.0)
                        if "ACK_CHUNK_READY" not in resp:
                            raise Exception("Expected ACK_CHUNK_READY")
                    except asyncio.TimeoutError:
                        raise Exception("Timeout waiting for ACK_CHUNK_READY")
                        
                    await client.write_gatt_char(UART_RX_CHAR_UUID, chunk)
                    
                    try:
                        resp = await asyncio.wait_for(rx_queue.get(), timeout=3.0)
                        if "ACK_CHUNK_OK" not in resp:
                            raise Exception("Expected ACK_CHUNK_OK")
                    except asyncio.TimeoutError:
                        raise Exception("Timeout waiting for ACK_CHUNK_OK")
                        
                    sent += chunk_len
                    pct = int(sent*100/filesize)
                    self.root.after(0, lambda p=pct: self.status.set(f"Uploading... {p}%"))
            
            await client.write_gatt_char(UART_RX_CHAR_UUID, b"END\n")
            try:
                await asyncio.wait_for(rx_queue.get(), timeout=3.0)
            except:
                pass # ignore if missing DONE ack
                
            self.root.after(0, lambda: self.status.set("BLE Upload Complete!"))
            self.root.after(0, lambda: messagebox.showinfo("Success", "File uploaded successfully via BLE!"))

if __name__ == "__main__":
    root = tk.Tk()
    app = MacroTool(root)
    root.mainloop()
