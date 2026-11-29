#include "web_portal.h"
#include <WiFi.h>

// Global instance
WebPortal webPortal;

// Minified embedded Web UI (HTML5, Modern CSS, Responsive Vanilla JS)
static const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>CYD-35 // RETRO DESK CONSOLE</title>
<style>
:root {
  --bg: #090c10;
  --surface: #0f141c;
  --surface-card: #141b26;
  --surface-border: #243042;
  --primary: #ffb703;
  --neon-green: #39ff14;
  --neon-cyan: #00f0ff;
  --neon-pink: #ff2a85;
  --accent: #38bdf8;
  --danger: #f87171;
  --text: #e6edf3;
  --text-dim: #7d8b9f;
  --card-radius: 4px;
}
* { box-sizing: border-box; margin: 0; padding: 0; font-family: ui-monospace, 'Cascadia Code', 'Source Code Pro', Menlo, Consolas, 'Courier New', monospace; }
body {
  background: var(--bg);
  background-image: 
    linear-gradient(rgba(18, 24, 38, 0.4) 1px, transparent 1px),
    linear-gradient(90deg, rgba(18, 24, 38, 0.4) 1px, transparent 1px);
  background-size: 24px 24px;
  color: var(--text);
  min-height: 100vh;
  padding: 16px;
  display: flex;
  justify-content: center;
}
.container { width: 100%; max-width: 980px; display: flex; flex-direction: column; gap: 16px; }

/* CRT Scanline & Terminal Header */
header {
  background: var(--surface);
  border: 2px solid var(--surface-border);
  box-shadow: 4px 4px 0px #020406;
  padding: 16px 20px;
  border-radius: var(--card-radius);
  display: flex;
  align-items: center;
  justify-content: space-between;
  flex-wrap: wrap;
  gap: 12px;
}
header h1 {
  font-size: 1.25rem;
  font-weight: 800;
  color: var(--primary);
  display: flex;
  align-items: center;
  gap: 10px;
  letter-spacing: 0.5px;
  text-shadow: 0 0 8px rgba(255, 183, 3, 0.4);
}
.badge {
  font-size: 0.72rem;
  padding: 4px 10px;
  border-radius: 2px;
  font-weight: 700;
  letter-spacing: 0.5px;
  display: inline-flex;
  align-items: center;
  gap: 6px;
}
.badge-online { background: rgba(57, 255, 20, 0.12); color: var(--neon-green); border: 1px solid var(--neon-green); text-shadow: 0 0 6px rgba(57, 255, 20, 0.5); }
.badge-offline { background: rgba(248, 113, 113, 0.15); color: var(--danger); border: 1px solid var(--danger); }
.led-dot { width: 8px; height: 8px; border-radius: 50%; background: var(--neon-green); box-shadow: 0 0 6px var(--neon-green); animation: pulse 2s infinite; }
@keyframes pulse { 0%, 100% { opacity: 1; } 50% { opacity: 0.3; } }

/* Telemetry Dashboard Ribbon */
.telemetry-bar {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(130px, 1fr));
  gap: 10px;
}
.tel-item {
  background: var(--surface-card);
  border: 1px solid var(--surface-border);
  box-shadow: 2px 2px 0px #020406;
  padding: 10px 14px;
  border-radius: 2px;
  display: flex;
  flex-direction: column;
  gap: 3px;
}
.tel-label { font-size: 0.68rem; color: var(--text-dim); text-transform: uppercase; letter-spacing: 0.5px; }
.tel-val { font-size: 1.0rem; font-weight: 700; color: var(--neon-cyan); letter-spacing: 0.5px; }

/* Retro Cartridge Tabs */
.tabs-nav {
  display: flex;
  gap: 6px;
  overflow-x: auto;
  border-bottom: 2px solid var(--surface-border);
  padding-bottom: 2px;
}
.tab-btn {
  background: var(--surface);
  border: 2px solid var(--surface-border);
  border-bottom: none;
  box-shadow: 2px -2px 0px #020406;
  color: var(--text-dim);
  padding: 10px 16px;
  border-radius: 4px 4px 0 0;
  cursor: pointer;
  font-size: 0.78rem;
  font-weight: 700;
  letter-spacing: 0.5px;
  text-transform: uppercase;
  transition: all 0.15s ease;
  white-space: nowrap;
}
.tab-btn:hover { color: var(--text); background: var(--surface-card); border-color: var(--primary); }
.tab-btn.active {
  background: var(--surface-card);
  color: var(--primary);
  border-color: var(--primary);
  border-bottom: 2px solid var(--surface-card);
  margin-bottom: -2px;
  text-shadow: 0 0 6px rgba(255, 183, 3, 0.4);
}

/* Card Container */
.tab-content { display: none; }
.tab-content.active { display: flex; flex-direction: column; gap: 16px; }

.card {
  background: var(--surface);
  border: 2px solid var(--surface-border);
  box-shadow: 4px 4px 0px #020406;
  border-radius: var(--card-radius);
  padding: 20px;
  display: flex;
  flex-direction: column;
  gap: 16px;
}
.card h2 {
  font-size: 1.05rem;
  color: var(--neon-cyan);
  display: flex;
  align-items: center;
  gap: 8px;
  border-bottom: 1px solid var(--surface-border);
  padding-bottom: 10px;
  letter-spacing: 0.5px;
  text-transform: uppercase;
}
.card h3 { font-size: 0.9rem; color: var(--primary); letter-spacing: 0.5px; text-transform: uppercase; }

/* Grid Forms */
.grid-2 { display: grid; grid-template-columns: repeat(auto-fit, minmax(260px, 1fr)); gap: 14px; }
.form-group { display: flex; flex-direction: column; gap: 6px; }
label { font-size: 0.75rem; color: var(--text-dim); text-transform: uppercase; font-weight: 700; letter-spacing: 0.5px; }
input[type="text"], input[type="password"], input[type="number"], select {
  background: #090c10;
  border: 1px solid var(--surface-border);
  color: var(--text);
  padding: 10px 12px;
  border-radius: 2px;
  font-size: 0.85rem;
  outline: none;
  font-family: inherit;
  transition: border-color 0.15s;
}
input:focus, select:focus {
  border-color: var(--neon-cyan);
  box-shadow: 0 0 8px rgba(0, 240, 255, 0.3);
}

/* Retro Chunky Buttons */
.btn {
  background: #141b26;
  color: var(--text);
  border: 2px solid var(--surface-border);
  box-shadow: 0 4px 0 #020406;
  padding: 10px 18px;
  border-radius: 2px;
  font-size: 0.8rem;
  font-weight: 800;
  letter-spacing: 0.5px;
  text-transform: uppercase;
  cursor: pointer;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 8px;
  transition: all 0.1s ease;
  font-family: inherit;
}
.btn:hover { border-color: var(--accent); color: var(--accent); }
.btn:active { transform: translateY(2px); box-shadow: 0 2px 0 #020406; }
.btn-primary { background: #1a2718; color: var(--neon-green); border-color: var(--neon-green); text-shadow: 0 0 6px rgba(57, 255, 20, 0.4); }
.btn-primary:hover { background: #223820; border-color: var(--neon-green); color: #fff; }
.btn-danger { background: #2a1518; color: var(--danger); border-color: var(--danger); }
.btn-danger:hover { background: #3d1c22; color: #fff; }
.btn-amber { background: #261c10; color: var(--primary); border-color: var(--primary); }
.btn-amber:hover { background: #3b2a14; color: #fff; }

/* Switch Toggle (Arcade Style) */
.switch-wrap { display: flex; align-items: center; justify-content: space-between; padding: 6px 0; }
.switch { position: relative; display: inline-block; width: 46px; height: 24px; }
.switch input { opacity: 0; width: 0; height: 0; }
.slider {
  position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0;
  background-color: #1a2230;
  border: 1px solid var(--surface-border);
  transition: .2s;
  border-radius: 2px;
}
.slider:before {
  position: absolute; content: ""; height: 16px; width: 16px; left: 3px; bottom: 3px;
  background-color: var(--text-dim);
  transition: .2s;
  border-radius: 1px;
}
input:checked + .slider { background-color: rgba(57, 255, 20, 0.25); border-color: var(--neon-green); }
input:checked + .slider:before { transform: translateX(22px); background-color: var(--neon-green); box-shadow: 0 0 6px var(--neon-green); }

/* Range Slider */
input[type="range"] {
  -webkit-appearance: none;
  width: 100%;
  height: 8px;
  border-radius: 2px;
  background: #090c10;
  border: 1px solid var(--surface-border);
  outline: none;
}
input[type="range"]::-webkit-slider-thumb {
  -webkit-appearance: none;
  appearance: none;
  width: 20px;
  height: 20px;
  border-radius: 2px;
  background: var(--primary);
  border: 2px solid #000;
  cursor: pointer;
  box-shadow: 0 0 6px var(--primary);
}

/* 17 Themes Gallery Grid */
.theme-grid {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(200px, 1fr));
  gap: 12px;
}
.theme-card {
  background: var(--surface-card);
  border: 2px solid var(--surface-border);
  box-shadow: 3px 3px 0px #020406;
  border-radius: 3px;
  padding: 14px;
  cursor: pointer;
  transition: all 0.15s ease;
  position: relative;
  display: flex;
  flex-direction: column;
  gap: 6px;
}
.theme-card:hover {
  border-color: var(--primary);
  transform: translateY(-2px);
  box-shadow: 4px 6px 0px #020406;
}
.theme-card.active {
  border-color: var(--neon-green);
  background: #111e18;
  box-shadow: 0 0 10px rgba(57, 255, 20, 0.3), 3px 3px 0px #020406;
}
.theme-badge-num {
  font-size: 0.65rem;
  font-weight: 800;
  color: var(--neon-cyan);
  letter-spacing: 0.5px;
}
.theme-title {
  font-size: 0.88rem;
  font-weight: 800;
  color: var(--text);
  letter-spacing: 0.5px;
}
.theme-card.active .theme-title { color: var(--neon-green); text-shadow: 0 0 6px rgba(57, 255, 20, 0.4); }
.theme-desc { font-size: 0.72rem; color: var(--text-dim); line-height: 1.3; }
.theme-tag {
  align-self: flex-start;
  margin-top: auto;
  font-size: 0.62rem;
  padding: 2px 6px;
  border-radius: 2px;
  background: #090c10;
  border: 1px solid var(--surface-border);
  color: var(--primary);
  text-transform: uppercase;
}
.badge-active-pill {
  position: absolute;
  top: 8px;
  right: 8px;
  background: var(--neon-green);
  color: #000;
  font-size: 0.62rem;
  font-weight: 900;
  padding: 2px 6px;
  border-radius: 2px;
  letter-spacing: 0.5px;
  box-shadow: 0 0 6px var(--neon-green);
}

/* GIF Drag & Drop Vault */
.dropzone {
  border: 2px dashed var(--neon-cyan);
  background: #0a111a;
  border-radius: 4px;
  padding: 30px 20px;
  text-align: center;
  cursor: pointer;
  transition: all 0.2s ease;
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 8px;
}
.dropzone:hover, .dropzone.dragover {
  background: #112030;
  border-color: var(--neon-green);
  box-shadow: 0 0 12px rgba(0, 240, 255, 0.3);
}
.dropzone strong { font-size: 0.9rem; color: var(--neon-cyan); letter-spacing: 0.5px; }
.dropzone p { font-size: 0.72rem; color: var(--text-dim); }

/* Progress Bar */
.progress-bar-wrap {
  width: 100%;
  height: 12px;
  background: #090c10;
  border: 1px solid var(--surface-border);
  border-radius: 2px;
  overflow: hidden;
  display: none;
  margin-top: 8px;
}
.progress-bar {
  width: 0%;
  height: 100%;
  background: linear-gradient(90deg, var(--neon-cyan), var(--neon-green));
  box-shadow: 0 0 8px var(--neon-green);
  transition: width 0.15s ease;
}

/* GIF Gallery Cards */
.gif-grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(170px, 1fr)); gap: 14px; margin-top: 10px; }
.gif-card {
  background: var(--surface-card);
  border: 2px solid var(--surface-border);
  box-shadow: 3px 3px 0px #020406;
  border-radius: 3px;
  overflow: hidden;
  display: flex;
  flex-direction: column;
  position: relative;
}
.gif-card.active-gif {
  border-color: var(--neon-green);
  box-shadow: 0 0 10px rgba(57, 255, 20, 0.3), 3px 3px 0px #020406;
}
.gif-thumb {
  width: 100%;
  height: 110px;
  object-fit: cover;
  background: #000;
  border-bottom: 1px solid var(--surface-border);
}
.gif-meta { padding: 10px; display: flex; flex-direction: column; gap: 4px; flex: 1; }
.gif-name { font-size: 0.75rem; font-weight: 700; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; color: var(--text); }
.gif-size { font-size: 0.68rem; color: var(--text-dim); }
.gif-actions { display: flex; gap: 6px; margin-top: 8px; }
.gif-actions button {
  flex: 1;
  padding: 6px 8px;
  font-size: 0.7rem;
  font-weight: 800;
  border-radius: 2px;
  border: 1px solid var(--surface-border);
  cursor: pointer;
  text-transform: uppercase;
  font-family: inherit;
}
.btn-select { background: #16241a; color: var(--neon-green); border-color: var(--neon-green) !important; }
.btn-del { background: #261618; color: var(--danger); border-color: var(--danger) !important; }

/* Pomodoro LCD Display */
.pomo-lcd {
  background: #050b07;
  border: 2px solid var(--neon-green);
  box-shadow: inset 0 0 12px rgba(57, 255, 20, 0.2), 0 0 8px rgba(57, 255, 20, 0.2);
  padding: 24px;
  border-radius: 4px;
  text-align: center;
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 10px;
}
.pomo-digits {
  font-size: 3.5rem;
  font-weight: 900;
  color: var(--neon-green);
  text-shadow: 0 0 14px rgba(57, 255, 20, 0.7);
  letter-spacing: 2px;
}
.pomo-modes { display: flex; gap: 8px; justify-content: center; flex-wrap: wrap; }
.pomo-mode-btn {
  background: #090c10;
  border: 1px solid var(--surface-border);
  color: var(--text-dim);
  padding: 6px 12px;
  font-size: 0.72rem;
  font-weight: 700;
  border-radius: 2px;
  cursor: pointer;
  text-transform: uppercase;
  font-family: inherit;
}
.pomo-mode-btn.active {
  background: rgba(57, 255, 20, 0.15);
  border-color: var(--neon-green);
  color: var(--neon-green);
  text-shadow: 0 0 6px var(--neon-green);
}

/* IoT Switch Plates */
.iot-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 12px; }
.iot-card {
  background: var(--surface-card);
  border: 2px solid var(--surface-border);
  box-shadow: 3px 3px 0px #020406;
  padding: 14px;
  border-radius: 3px;
  display: flex;
  align-items: center;
  justify-content: space-between;
}
.iot-title { font-size: 0.82rem; font-weight: 700; color: var(--text); }
.iot-led { width: 10px; height: 10px; border-radius: 50%; background: #243042; }
.iot-led.active { background: var(--neon-green); box-shadow: 0 0 8px var(--neon-green); }

/* Retro Terminal Toast */
#toast {
  position: fixed;
  bottom: 24px;
  right: 24px;
  background: #0c121c;
  color: var(--neon-green);
  border: 2px solid var(--neon-green);
  box-shadow: 0 0 14px rgba(57, 255, 20, 0.4), 4px 4px 0px #000;
  padding: 12px 20px;
  border-radius: 2px;
  font-size: 0.8rem;
  font-weight: 800;
  letter-spacing: 0.5px;
  display: none;
  z-index: 9999;
  text-shadow: 0 0 6px rgba(57, 255, 20, 0.6);
}
#toast.error {
  color: var(--danger);
  border-color: var(--danger);
  box-shadow: 0 0 14px rgba(248, 113, 113, 0.4), 4px 4px 0px #000;
  text-shadow: 0 0 6px rgba(248, 113, 113, 0.6);
}
</style>
</head>
<body>
<div class="container">
  <!-- Retro Header -->
  <header>
    <h1>&#9881; CYD-35 // RETRO DESK CONSOLE</h1>
    <div style="display:flex; align-items:center; gap:10px;">
      <span class="badge badge-online" id="wifi-badge"><span class="led-dot"></span> [CONNECTED]</span>
      <button class="btn btn-amber" onclick="rebootDevice()" style="padding: 6px 12px; font-size: 0.72rem;">&#9851; REBOOT</button>
    </div>
  </header>

  <!-- Live Telemetry Ribbon -->
  <div class="telemetry-bar">
    <div class="tel-item">
      <span class="tel-label">SYSTEM TIME</span>
      <span class="tel-val" id="tel-time">--:--:--</span>
    </div>
    <div class="tel-item">
      <span class="tel-label">TEMPERATURE</span>
      <span class="tel-val" id="tel-weather">--.-&deg;C</span>
    </div>
    <div class="tel-item">
      <span class="tel-label">FREE HEAP RAM</span>
      <span class="tel-val" id="tel-heap">-- KB</span>
    </div>
    <div class="tel-item">
      <span class="tel-label">STORAGE (LFS)</span>
      <span class="tel-val" id="tel-storage">-- MB</span>
    </div>
  </div>

  <!-- Cartridge Navigation Tabs -->
  <div class="tabs-nav">
    <button class="tab-btn active" onclick="switchTab('tab-themes')">&#9654; 01: THEMES</button>
    <button class="tab-btn" onclick="switchTab('tab-display')">&#9654; 02: DISPLAY</button>
    <button class="tab-btn" onclick="switchTab('tab-gifs')">&#9654; 03: GIF VAULT</button>
    <button class="tab-btn" onclick="switchTab('tab-time')">&#9654; 04: TIME &amp; NET</button>
    <button class="tab-btn" onclick="switchTab('tab-wifi')">&#9654; 05: WI-FI SETUP</button>
    <button class="tab-btn" onclick="switchTab('tab-widgets')">&#9654; 06: WIDGETS</button>
  </div>

  <!-- Tab 1: Themes Gallery -->
  <div id="tab-themes" class="tab-content active">
    <div class="card">
      <h2>&#9776; WATCH FACE GALLERY (16 TEMPLATES + GIF WALLPAPER)</h2>
      <div class="theme-grid" id="theme-grid-container">
        <!-- 01 Minimal Bold -->
        <div class="theme-card" id="theme-0" onclick="setTheme(0)">
          <span class="theme-badge-num">[THEME #01]</span>
          <div class="theme-title">Minimalist Bold</div>
          <div class="theme-desc">Chữ số giờ phút typographic tương phản cao, tối giản tinh tế phong cách Đức.</div>
          <span class="theme-tag">Bold Typo</span>
        </div>
        <!-- 02 Classic Flip -->
        <div class="theme-card" id="theme-1" onclick="setTheme(1)">
          <span class="theme-badge-num">[THEME #02]</span>
          <div class="theme-title">Classic Split-Flap</div>
          <div class="theme-desc">Đồng hồ lật cơ học cổ điển với hiệu ứng gập 3D mượt mà cho giây, phút, giờ.</div>
          <span class="theme-tag">Mechanical Flip</span>
        </div>
        <!-- 03 Cyber HUD -->
        <div class="theme-card" id="theme-2" onclick="setTheme(2)">
          <span class="theme-badge-num">[THEME #03]</span>
          <div class="theme-title">Cyberpunk Neon HUD</div>
          <div class="theme-desc">Giao diện buồng lái Sci-Fi neon xanh ngọc &amp; hồng cánh sen với vòng đo tiến độ.</div>
          <span class="theme-tag">Sci-Fi Neon</span>
        </div>
        <!-- 04 Pomodoro -->
        <div class="theme-card" id="theme-3" onclick="setTheme(3)">
          <span class="theme-badge-num">[THEME #04]</span>
          <div class="theme-title">Pomodoro Focus Timer</div>
          <div class="theme-desc">Đồng hồ đếm ngược 25/5 làm việc tập trung, tích hợp đếm chu kỳ hoàn thành.</div>
          <span class="theme-tag">Productivity</span>
        </div>
        <!-- 05 Weather Station -->
        <div class="theme-card" id="theme-4" onclick="setTheme(4)">
          <span class="theme-badge-num">[THEME #05]</span>
          <div class="theme-title">Weather &amp; Desk Station</div>
          <div class="theme-desc">Trạm thời tiết bàn làm việc: nhiệt độ, độ ẩm, áp suất, icon mây trời sống động.</div>
          <span class="theme-tag">Telemetry</span>
        </div>
        <!-- 06 Braun Classic -->
        <div class="theme-card" id="theme-5" onclick="setTheme(5)">
          <span class="theme-badge-num">[THEME #06]</span>
          <div class="theme-title">Braun / Dieter Rams</div>
          <div class="theme-desc">Thiết kế công nghiệp tối giản phong cách Bauhaus/Braun: số vector thanh mảnh.</div>
          <span class="theme-tag">Modern Minimal</span>
        </div>
        <!-- 07 Nixie Tube -->
        <div class="theme-card" id="theme-6" onclick="setTheme(6)">
          <span class="theme-badge-num">[THEME #07]</span>
          <div class="theme-title">Nixie Tube Warm Glow</div>
          <div class="theme-desc">Đèn khí phát sáng chân không retro phong cách Steampunk thập niên 60-70.</div>
          <span class="theme-tag">Vintage Vacuum</span>
        </div>
        <!-- 08 Terminal Hacker -->
        <div class="theme-card" id="theme-7" onclick="setTheme(7)">
          <span class="theme-badge-num">[THEME #08]</span>
          <div class="theme-title">Matrix / Terminal Hacker</div>
          <div class="theme-desc">Màn hình xanh lá phosphor CRT cổ điển, hiệu ứng ma trận ký tự rơi phong cách Hacker.</div>
          <span class="theme-tag">Green Phosphor</span>
        </div>
        <!-- 09 Swiss Railway -->
        <div class="theme-card" id="theme-8" onclick="setTheme(8)">
          <span class="theme-badge-num">[THEME #09]</span>
          <div class="theme-title">Swiss Railway Mondaine</div>
          <div class="theme-desc">Mặt đồng hồ kim ga tàu Thụy Sĩ kinh điển: kim giây chấm tròn đỏ quét mượt mà.</div>
          <span class="theme-tag">Swiss Dial</span>
        </div>
        <!-- 10 Weather Focus -->
        <div class="theme-card" id="theme-9" onclick="setTheme(9)">
          <span class="theme-badge-num">[THEME #10]</span>
          <div class="theme-title">Weather Focus Radar</div>
          <div class="theme-desc">Bố cục tập trung thời tiết: biểu tượng giọt mưa, vòm nhiệt kế, dự báo môi trường.</div>
          <span class="theme-tag">Weather Focus</span>
        </div>
        <!-- 11 Steampunk Nixie Shelf -->
        <div class="theme-card" id="theme-10" onclick="setTheme(10)">
          <span class="theme-badge-num">[THEME #11]</span>
          <div class="theme-title">Steampunk Nixie Shelf</div>
          <div class="theme-desc">Kệ gỗ bóng đèn điện tử Nixie ấm cúng với đế đồng thau và bóng đổ chân thực.</div>
          <span class="theme-tag">Steampunk Shelf</span>
        </div>
        <!-- 12 Split Binary & Digital -->
        <div class="theme-card" id="theme-11" onclick="setTheme(11)">
          <span class="theme-badge-num">[THEME #12]</span>
          <div class="theme-title">Split Binary &amp; Digital</div>
          <div class="theme-desc">Đồng hồ nhị phân kỹ sư kết hợp hiển thị số LED và thanh ma trận bit lấp lánh.</div>
          <span class="theme-tag">Binary Engineer</span>
        </div>
        <!-- 13 Pixel Art Landscape -->
        <div class="theme-card" id="theme-12" onclick="setTheme(12)">
          <span class="theme-badge-num">[THEME #13]</span>
          <div class="theme-title">Pixel Art Landscape</div>
          <div class="theme-desc">Hoàng hôn 8-Bit tuyệt đẹp, rặng núi tím, thông xanh và chữ số Arcade cỡ lớn gấp đôi.</div>
          <span class="theme-tag">8-Bit Pixel</span>
        </div>
        <!-- 14 Neon Night Arcade -->
        <div class="theme-card" id="theme-13" onclick="setTheme(13)">
          <span class="theme-badge-num">[THEME #14]</span>
          <div class="theme-title">Neon Night Arcade</div>
          <div class="theme-desc">Bảng đèn LED 7 đoạn đường phố neon, tường gạch tối và hiệu ứng phát quang rực rỡ.</div>
          <span class="theme-tag">7-Segment Neon</span>
        </div>
        <!-- 15 Anime Chibi Companion -->
        <div class="theme-card" id="theme-14" onclick="setTheme(14)">
          <span class="theme-badge-num">[THEME #15]</span>
          <div class="theme-title">Anime Chibi Companion</div>
          <div class="theme-desc">Cặp đôi chibi Anime Nhật Bản đáng yêu với hiệu ứng mắt chớp và hộp thẻ thời gian pastel.</div>
          <span class="theme-tag">Anime Chibi</span>
        </div>
        <!-- 16 Analog Minimal Dial -->
        <div class="theme-card" id="theme-15" onclick="setTheme(15)">
          <span class="theme-badge-num">[THEME #16]</span>
          <div class="theme-title">Analog Minimal Dial</div>
          <div class="theme-desc">Mặt kim đồng hồ kim loại chải vân xước, kim giờ/phút/giây chuyển động mượt 60 FPS.</div>
          <span class="theme-tag">Pure Analog</span>
        </div>
        <!-- 17 GIF Animated Wallpaper -->
        <div class="theme-card" id="theme-16" onclick="setTheme(16)">
          <span class="theme-badge-num">[THEME #17]</span>
          <div class="theme-title">GIF Animated Wallpaper</div>
          <div class="theme-desc">Hình nền ảnh GIF động toàn màn hình phát trực tiếp từ LittleFS kèm đồng hồ HUD.</div>
          <span class="theme-tag">Animated GIF</span>
        </div>
      </div>
    </div>
  </div>

  <!-- Tab 2: Display Settings -->
  <div id="tab-display" class="tab-content">
    <div class="card">
      <h2>&#9737; DISPLAY &amp; BRIGHTNESS HARDWARE</h2>
      <div class="form-group">
        <div class="switch-wrap">
          <label>Animations &amp; Transitions (60 FPS)</label>
          <label class="switch">
            <input type="checkbox" id="cfg-anim" onchange="submitDisplaySettings()">
            <span class="slider"></span>
          </label>
        </div>
      </div>
      <div class="form-group">
        <div class="switch-wrap">
          <label>Auto Brightness (LDR Sensor ADC34)</label>
          <label class="switch">
            <input type="checkbox" id="cfg-autobright" onchange="toggleAutoBright(this.checked)">
            <span class="slider"></span>
          </label>
        </div>
      </div>
      <div class="form-group" id="manual-bright-wrap">
        <div style="display:flex; justify-content:space-between;">
          <label>Manual Backlight PWM Level</label>
          <span id="bright-val" style="color:var(--primary); font-weight:700;">255</span>
        </div>
        <input type="range" id="cfg-bright" min="15" max="255" value="255" oninput="document.getElementById('bright-val').innerText = this.value" onchange="submitDisplaySettings()">
      </div>
    </div>
  </div>

  <!-- Tab 3: GIF Vault -->
  <div id="tab-gifs" class="tab-content">
    <div class="card">
      <h2>&#9650; UPLOAD ANIMATED GIF (THEME #17)</h2>
      <label for="file-input" class="dropzone" id="drop-area">
        <input type="file" id="file-input" accept=".gif" style="display:none" onchange="handleFileSelect(this.files)">
        <div style="font-size: 2.2rem; color: var(--neon-cyan);">&#9650;</div>
        <strong>[ CLICK TO BROWSE OR DRAG &amp; DROP .GIF FILE HERE ]</strong>
        <p>Target size: 480x320 landscape or smaller // File stores directly to LittleFS &amp; auto-activates on display</p>
      </label>
      <div class="progress-bar-wrap" id="upload-progress-wrap">
        <div class="progress-bar" id="upload-progress"></div>
      </div>
      <div id="upload-status" style="font-size: 0.8rem; color: var(--neon-cyan); text-align: center; margin-top: 6px;"></div>
    </div>

    <div class="card">
      <h2>&#9642; STORED GIF ARCHIVE</h2>
      <div id="gif-empty-msg" style="color: var(--text-dim); font-size: 0.85rem; text-align: center; padding: 20px;">
        [ NO GIF FILES FOUND IN LITTLEFS STORAGE. UPLOAD ONE ABOVE! ]
      </div>
      <div class="gif-grid" id="gif-container"></div>
    </div>
  </div>

  <!-- Tab 4: Time & Location -->
  <div id="tab-time" class="tab-content">
    <div class="card">
      <h2>&#9203; NTP TIME SERVER &amp; TIMEZONE</h2>
      <div class="grid-2">
        <div class="form-group">
          <label>NTP Pool Host</label>
          <input type="text" id="cfg-ntp" value="pool.ntp.org" placeholder="pool.ntp.org">
        </div>
        <div class="form-group">
          <label>Timezone (Hours offset from UTC)</label>
          <select id="cfg-tz-hours">
            <option value="-12">UTC-12:00</option>
            <option value="-11">UTC-11:00</option>
            <option value="-10">UTC-10:00 (Hawaii)</option>
            <option value="-9">UTC-09:00 (Alaska)</option>
            <option value="-8">UTC-08:00 (PST/Pacific)</option>
            <option value="-7">UTC-07:00 (MST/Mountain)</option>
            <option value="-6">UTC-06:00 (CST/Central)</option>
            <option value="-5">UTC-05:00 (EST/Eastern)</option>
            <option value="-4">UTC-04:00 (Atlantic)</option>
            <option value="-3">UTC-03:00 (Brazil/Buenos Aires)</option>
            <option value="0">UTC+00:00 (London/GMT)</option>
            <option value="1">UTC+01:00 (Paris/Berlin)</option>
            <option value="2">UTC+02:00 (Cairo/Athens)</option>
            <option value="3">UTC+03:00 (Moscow/Riyadh)</option>
            <option value="5">UTC+05:00 (Pakistan)</option>
            <option value="7" selected>UTC+07:00 (Vietnam / Bangkok / Jakarta)</option>
            <option value="8">UTC+08:00 (Singapore / Beijing)</option>
            <option value="9">UTC+09:00 (Tokyo / Seoul)</option>
            <option value="10">UTC+10:00 (Sydney)</option>
            <option value="12">UTC+12:00 (Auckland)</option>
          </select>
        </div>
      </div>
      <div class="form-group">
        <div class="switch-wrap">
          <label>Automatic IP Geolocation for Weather</label>
          <label class="switch">
            <input type="checkbox" id="cfg-autoloc" checked onchange="toggleAutoLoc(this.checked)">
            <span class="slider"></span>
          </label>
        </div>
      </div>
      <div id="manual-loc-wrap" style="display:none;" class="grid-2">
        <div class="form-group">
          <label>City Name</label>
          <input type="text" id="cfg-city" placeholder="Ho Chi Minh City">
        </div>
        <div class="form-group">
          <label>Country Code</label>
          <input type="text" id="cfg-country" placeholder="VN">
        </div>
        <div class="form-group">
          <label>Latitude</label>
          <input type="number" id="cfg-lat" step="0.0001" placeholder="10.8231">
        </div>
        <div class="form-group">
          <label>Longitude</label>
          <input type="number" id="cfg-lon" step="0.0001" placeholder="106.6297">
        </div>
      </div>
      <button class="btn btn-primary" onclick="saveTimeLocSettings()" style="align-self:flex-start;">[ SAVE TIME &amp; LOCATION ]</button>
    </div>
  </div>

  <!-- Tab 5: Wi-Fi Setup -->
  <div id="tab-wifi" class="tab-content">
    <div class="card">
      <h2>&#128246; WI-FI CONNECTION SETUP</h2>
      <div class="form-group">
        <label>Select Detected Network</label>
        <div style="display:flex; gap:10px;">
          <select id="wifi-select" style="flex:1;" onchange="if(this.value) document.getElementById('wifi-ssid').value = this.value">
            <option value="">[ SELECT SCANNED SSID ]</option>
          </select>
          <button class="btn btn-primary" id="btn-scan" onclick="scanWifi()">[ SCAN ]</button>
        </div>
        <div id="scan-results-wrap" style="display:none; font-size: 0.75rem; color: var(--neon-cyan); margin-top: 4px;"></div>
      </div>
      <div class="grid-2">
        <div class="form-group">
          <label>SSID / Network Name</label>
          <input type="text" id="wifi-ssid" placeholder="Enter Wi-Fi SSID">
        </div>
        <div class="form-group">
          <label>Password</label>
          <input type="password" id="wifi-pass" placeholder="Enter Wi-Fi Password">
        </div>
      </div>
      <button class="btn btn-primary" onclick="saveWifi()" style="align-self:flex-start;">[ CONNECT TO WI-FI ]</button>
    </div>
  </div>

  <!-- Tab 6: Widgets (Pomodoro & Smart Home) -->
  <div id="tab-widgets" class="tab-content">
    <div class="card">
      <h2>&#9201; POMODORO FOCUS TIMER (THEME #04)</h2>
      <div class="pomo-lcd">
        <div class="pomo-modes">
          <button class="pomo-mode-btn" id="pomo-m0" onclick="setPomoMode(0)">[ FOCUS (25M) ]</button>
          <button class="pomo-mode-btn" id="pomo-m1" onclick="setPomoMode(1)">[ SHORT BREAK (5M) ]</button>
          <button class="pomo-mode-btn" id="pomo-m2" onclick="setPomoMode(2)">[ LONG BREAK (15M) ]</button>
        </div>
        <div class="pomo-digits" id="pomo-display">25:00</div>
        <div style="display:flex; gap:10px;">
          <button class="btn btn-primary" id="btn-pomo-toggle" onclick="pomoAction('toggle')">[ START ]</button>
          <button class="btn btn-amber" onclick="pomoAction('reset')">[ RESET ]</button>
          <button class="btn" onclick="pomoAction('mode')">[ SKIP MODE ]</button>
        </div>
        <div style="font-size:0.75rem; color:var(--text-dim);" id="pomo-count">Completed: 0 sessions</div>
      </div>
    </div>

    <div class="card">
      <h2>&#9889; SMART HOME &amp; DESK IOT SWITCHES</h2>
      <div class="iot-grid">
        <div class="iot-card">
          <div class="iot-title">&#128161; DESK LAMP</div>
          <div style="display:flex; align-items:center; gap:12px;">
            <div class="iot-led" id="iot-led-0"></div>
            <label class="switch"><input type="checkbox" id="iot-sw-0" onchange="toggleIoT(0, this.checked)"><span class="slider"></span></label>
          </div>
        </div>
        <div class="iot-card">
          <div class="iot-title">&#128161; MONITOR LIGHTBAR</div>
          <div style="display:flex; align-items:center; gap:12px;">
            <div class="iot-led" id="iot-led-1"></div>
            <label class="switch"><input type="checkbox" id="iot-sw-1" onchange="toggleIoT(1, this.checked)"><span class="slider"></span></label>
          </div>
        </div>
        <div class="iot-card">
          <div class="iot-title">&#10052; DESK FAN</div>
          <div style="display:flex; align-items:center; gap:12px;">
            <div class="iot-led" id="iot-led-2"></div>
            <label class="switch"><input type="checkbox" id="iot-sw-2" onchange="toggleIoT(2, this.checked)"><span class="slider"></span></label>
          </div>
        </div>
        <div class="iot-card">
          <div class="iot-title">&#9889; AUX ACCESSORY</div>
          <div style="display:flex; align-items:center; gap:12px;">
            <div class="iot-led" id="iot-led-3"></div>
            <label class="switch"><input type="checkbox" id="iot-sw-3" onchange="toggleIoT(3, this.checked)"><span class="slider"></span></label>
          </div>
        </div>
      </div>
    </div>
  </div>
</div>

<div id="toast"></div>

<script>
let currentThemeIdx = 0;

function showToast(msg, type = "success") {
  const t = document.getElementById("toast");
  t.innerText = msg;
  t.className = type === "error" ? "error" : "";
  t.style.display = "block";
  setTimeout(() => { t.style.display = "none"; }, 3500);
}

function switchTab(tabId) {
  document.querySelectorAll(".tab-content").forEach(el => el.classList.remove("active"));
  document.querySelectorAll(".tab-btn").forEach(el => el.classList.remove("active"));
  const tabEl = document.getElementById(tabId);
  if (tabEl) tabEl.classList.add("active");
  const btn = Array.from(document.querySelectorAll(".tab-btn")).find(b => b.getAttribute("onclick").includes(tabId));
  if (btn) btn.classList.add("active");
  if (tabId === "tab-gifs") loadGifs();
  if (tabId === "tab-widgets") { loadPomo(); loadIoT(); }
}

function setThemeUI(idx) {
  currentThemeIdx = idx;
  document.querySelectorAll(".theme-card").forEach((card, i) => {
    const oldPill = card.querySelector(".badge-active-pill");
    if (oldPill) oldPill.remove();
    if (i === idx) {
      card.classList.add("active");
      const pill = document.createElement("span");
      pill.className = "badge-active-pill";
      pill.innerText = "[★ ACTIVE]";
      card.appendChild(pill);
    } else {
      card.classList.remove("active");
    }
  });
}

function setTheme(idx) {
  setThemeUI(idx);
  const el = document.getElementById("theme-" + idx);
  fetch("/api/config", {
    method: "POST",
    headers: { "Content-Type": "application/x-www-form-urlencoded" },
    body: "theme=" + idx
  }).then(r => r.json()).then(res => {
    const title = el ? el.querySelector(".theme-title").innerText : ("Theme " + idx);
    showToast("> [★] THEME SWITCHED: " + title);
  }).catch(e => showToast("> [X] FAILED TO SWITCH THEME", "error"));
}

function submitDisplaySettings() {
  const anim = document.getElementById("cfg-anim").checked ? 1 : 0;
  const autoBr = document.getElementById("cfg-autobright").checked ? 1 : 0;
  const bright = document.getElementById("cfg-bright").value;

  const params = new URLSearchParams();
  params.append("anim_enabled", anim);
  params.append("auto_brightness", autoBr);
  params.append("brightness", bright);

  fetch("/api/config", { method: "POST", body: params })
    .then(r => r.json())
    .then(res => showToast("> [✓] DISPLAY SETTINGS SAVED"))
    .catch(e => showToast("> [X] ERROR UPDATING DISPLAY", "error"));
}

function saveTimeLocSettings() {
  const ntp = document.getElementById("cfg-ntp").value.trim();
  const tz = document.getElementById("cfg-tz-hours").value;
  const autoLoc = document.getElementById("cfg-autoloc").checked ? 1 : 0;
  const city = document.getElementById("cfg-city").value.trim();
  const country = document.getElementById("cfg-country").value.trim();
  const lat = document.getElementById("cfg-lat").value;
  const lon = document.getElementById("cfg-lon").value;

  const params = new URLSearchParams();
  params.append("ntp_server", ntp);
  params.append("timezone_hours", tz);
  params.append("auto_location", autoLoc);
  params.append("city", city);
  params.append("country", country);
  params.append("latitude", lat);
  params.append("longitude", lon);

  fetch("/api/config", { method: "POST", body: params })
    .then(r => r.json())
    .then(res => showToast("> [✓] TIME & LOCATION SAVED"))
    .catch(e => showToast("> [X] ERROR SAVING SETTINGS", "error"));
}

function toggleAutoBright(checked) {
  document.getElementById("manual-bright-wrap").style.display = checked ? "none" : "block";
  submitDisplaySettings();
}

function toggleAutoLoc(checked) {
  document.getElementById("manual-loc-wrap").style.display = checked ? "none" : "grid";
}

function scanWifi() {
  const btn = document.getElementById("btn-scan");
  const resWrap = document.getElementById("scan-results-wrap");
  btn.disabled = true;
  btn.innerText = "[ SCANNING... ]";
  resWrap.style.display = "block";
  resWrap.innerText = "> Scanning 2.4GHz Wi-Fi networks in range...";

  fetch("/api/wifi/scan")
    .then(r => r.json())
    .then(networks => {
      btn.disabled = false;
      btn.innerText = "[ SCAN ]";
      const sel = document.getElementById("wifi-select");
      sel.innerHTML = '<option value="">[ SELECT SCANNED SSID ]</option>';
      if (!networks || networks.length === 0) {
        resWrap.innerText = "> No Wi-Fi networks found.";
        return;
      }
      resWrap.innerText = `> Found ${networks.length} networks:`;
      networks.forEach(net => {
        const opt = document.createElement("option");
        opt.value = net.ssid;
        opt.innerText = `${net.ssid} (${net.rssi} dBm, ${net.secure ? 'SECURE' : 'OPEN'})`;
        sel.appendChild(opt);
      });
    })
    .catch(e => {
      btn.disabled = false;
      btn.innerText = "[ SCAN ]";
      resWrap.innerText = "> Scan failed. Please retry.";
    });
}

function saveWifi() {
  const ssid = document.getElementById("wifi-ssid").value.trim();
  const pass = document.getElementById("wifi-pass").value;
  if (!ssid) {
    showToast("> [X] SSID CANNOT BE EMPTY!", "error");
    return;
  }
  const params = new URLSearchParams();
  params.append("ssid", ssid);
  params.append("pass", pass);

  fetch("/api/wifi", { method: "POST", body: params })
    .then(r => r.json())
    .then(res => showToast("> [✓] WI-FI CREDENTIALS SAVED! CONNECTING..."))
    .catch(e => showToast("> [X] ERROR SAVING WI-FI", "error"));
}

function loadAll() {
  fetch("/api/status")
    .then(r => r.json())
    .then(st => {
      if (st.system) {
        document.getElementById("tel-time").innerText = st.system.time || "--:--:--";
        document.getElementById("tel-heap").innerText = Math.round(st.system.heap / 1024) + " KB";
        document.getElementById("tel-storage").innerText = (st.system.lfs_total ? (st.system.lfs_total - st.system.lfs_used) / 1048576 : 0).toFixed(2) + " MB";
        document.getElementById("tel-weather").innerText = (st.system.temp ? st.system.temp.toFixed(1) : "--.-") + "\u00B0C";
      }
      if (st.wifi) {
        const badge = document.getElementById("wifi-badge");
        if (st.wifi.connected) {
          badge.className = "badge badge-online";
          badge.innerHTML = `<span class="led-dot"></span> [${st.wifi.ssid} // ${st.wifi.ip}]`;
        } else {
          badge.className = "badge badge-offline";
          badge.innerText = "[DISCONNECTED // AP ACTIVE]";
        }
      }
      if (st.config) {
        setThemeUI(st.config.theme);
        document.getElementById("cfg-anim").checked = st.config.anim_enabled;
        document.getElementById("cfg-autobright").checked = st.config.auto_brightness;
        document.getElementById("manual-bright-wrap").style.display = st.config.auto_brightness ? "none" : "block";
        document.getElementById("cfg-bright").value = st.config.brightness;
        document.getElementById("bright-val").innerText = st.config.brightness;
        document.getElementById("cfg-ntp").value = st.config.ntp_server || "pool.ntp.org";
        document.getElementById("cfg-tz-hours").value = st.config.timezone_hours !== undefined ? st.config.timezone_hours : 7;
        document.getElementById("cfg-autoloc").checked = st.config.auto_location;
        document.getElementById("manual-loc-wrap").style.display = st.config.auto_location ? "none" : "grid";
        document.getElementById("cfg-city").value = st.config.city || "";
        document.getElementById("cfg-country").value = st.config.country || "";
        document.getElementById("cfg-lat").value = st.config.latitude || "";
        document.getElementById("cfg-lon").value = st.config.longitude || "";
        document.getElementById("wifi-ssid").value = st.config.wifi_ssid || "";
      }
    })
    .catch(e => console.error(e));
}

function loadGifs() {
  fetch("/api/gifs")
    .then(r => r.json())
    .then(gifs => {
      const cont = document.getElementById("gif-container");
      const emptyMsg = document.getElementById("gif-empty-msg");
      if (!gifs || gifs.length === 0) {
        emptyMsg.style.display = "block";
        cont.innerHTML = "";
        return;
      }
      emptyMsg.style.display = "none";
      cont.innerHTML = "";
      gifs.forEach(g => {
        const card = document.createElement("div");
        card.className = "gif-card" + (g.active ? " active-gif" : "");
        const thumbUrl = "/api/gif/file?name=" + encodeURIComponent(g.path);
        const sizeKB = (g.size / 1024).toFixed(1);
        card.innerHTML = `
          ${g.active ? '<span class="badge-active-pill" style="top:6px;right:6px;">[★ ACTIVE]</span>' : ''}
          <img class="gif-thumb" src="${thumbUrl}" alt="${g.name}" loading="lazy">
          <div class="gif-meta">
            <div class="gif-name" title="${g.name}">${g.name}</div>
            <div class="gif-size">${sizeKB} KB</div>
            <div class="gif-actions">
              ${!g.active ? `<button class="btn-select" onclick="selectGif('${g.path}')">[ SELECT ]</button>` : ''}
              <button class="btn-del" onclick="deleteGif('${g.path}')">[ DEL ]</button>
            </div>
          </div>
        `;
        cont.appendChild(card);
      });
    })
    .catch(e => showToast("> [X] ERROR LOADING GIF LIST", "error"));
}

function selectGif(path) {
  const p = new URLSearchParams();
  p.append("path", path);
  fetch("/api/gif/select", { method: "POST", body: p })
    .then(r => r.json())
    .then(res => {
      showToast("> [★] GIF ACTIVATED ON DISPLAY!");
      setThemeUI(16);
      loadGifs();
    })
    .catch(e => showToast("> [X] FAILED TO SELECT GIF", "error"));
}

function deleteGif(path) {
  if (!confirm("Are you sure you want to delete " + path + "?")) return;
  const p = new URLSearchParams();
  p.append("path", path);
  fetch("/api/gif/delete", { method: "POST", body: p })
    .then(r => r.json())
    .then(res => {
      showToast("> [✓] GIF REMOVED FROM STORAGE");
      loadGifs();
    })
    .catch(e => showToast("> [X] FAILED TO DELETE", "error"));
}

// Drag & Drop File Upload
const dropArea = document.getElementById("drop-area");
['dragenter', 'dragover'].forEach(eventName => {
  dropArea.addEventListener(eventName, (e) => { e.preventDefault(); dropArea.classList.add('dragover'); }, false);
});
['dragleave', 'drop'].forEach(eventName => {
  dropArea.addEventListener(eventName, (e) => { e.preventDefault(); dropArea.classList.remove('dragover'); }, false);
});
dropArea.addEventListener('drop', (e) => {
  e.preventDefault();
  dropArea.classList.remove('dragover');
  const dt = e.dataTransfer;
  handleFileSelect(dt.files);
}, false);

function handleFileSelect(files) {
  if (!files || files.length === 0) return;
  const file = files[0];
  if (!file.name.toLowerCase().endsWith(".gif")) {
    showToast("> [X] ONLY .GIF FILES SUPPORTED!", "error");
    return;
  }

  // Clear input value so selecting the same file triggers onchange next time
  const fileInput = document.getElementById("file-input");
  if (fileInput) fileInput.value = "";

  const pWrap = document.getElementById("upload-progress-wrap");
  const pBar = document.getElementById("upload-progress");
  const status = document.getElementById("upload-status");

  pWrap.style.display = "block";
  pBar.style.width = "0%";
  status.innerText = "> UPLOADING " + file.name + "...";

  const formData = new FormData();
  formData.append("file", file, file.name);

  const xhr = new XMLHttpRequest();
  xhr.open("POST", "/api/gif/upload", true);

  xhr.upload.onprogress = function(e) {
    if (e.lengthComputable) {
      const pct = Math.round((e.loaded / e.total) * 100);
      pBar.style.width = pct + "%";
      status.innerText = `> UPLOADING: ${pct}% [${Math.round(e.loaded/1024)}KB / ${Math.round(e.total/1024)}KB]`;
    }
  };

  xhr.onload = function() {
    pWrap.style.display = "none";
    if (xhr.status === 200) {
      status.innerText = "> [✓] UPLOAD COMPLETE & ACTIVATED ON SCREEN!";
      showToast("> [★] GIF UPLOADED & ACTIVATED ON SCREEN!");
      setThemeUI(16);
      loadGifs();
    } else {
      status.innerText = "> [X] UPLOAD FAILED!";
      try {
        const err = JSON.parse(xhr.responseText);
        showToast("> [X] ERROR: " + (err.message || xhr.responseText), "error");
      } catch(e) {
        showToast("> [X] UPLOAD FAILED: " + xhr.responseText, "error");
      }
    }
  };

  xhr.onerror = function() {
    pWrap.style.display = "none";
    status.innerText = "> [X] NETWORK ERROR!";
    showToast("> [X] NETWORK CONNECTION ERROR", "error");
  };

  xhr.send(formData);
}

// Pomodoro Widget JS
function loadPomo() {
  fetch("/api/pomo")
    .then(r => r.json())
    .then(p => { updatePomoUI(p); })
    .catch(e => console.error(e));
}

function updatePomoUI(p) {
  const m = Math.floor(p.remaining / 60);
  const s = p.remaining % 60;
  document.getElementById("pomo-display").innerText =
    String(m).padStart(2, "0") + ":" + String(s).padStart(2, "0");
  document.getElementById("btn-pomo-toggle").innerText = p.running ? "[ PAUSE ]" : "[ START ]";
  document.getElementById("pomo-count").innerText = `Completed: ${p.completed} sessions`;

  [0, 1, 2].forEach(mode => {
    const el = document.getElementById("pomo-m" + mode);
    if (el) {
      if (mode === p.mode) el.classList.add("active");
      else el.classList.remove("active");
    }
  });
}

function pomoAction(act, val = 0) {
  const p = new URLSearchParams();
  p.append("action", act);
  if (val) p.append("val", val);
  fetch("/api/pomo", { method: "POST", body: p })
    .then(r => r.json())
    .then(res => { updatePomoUI(res); })
    .catch(e => showToast("> [X] POMODORO ERROR", "error"));
}

function setPomoMode(mode) { pomoAction("setMode", mode); }

// Smart Home IoT JS
function loadIoT() {
  fetch("/api/iot")
    .then(r => r.json())
    .then(data => {
      if (data.devices) {
        data.devices.forEach((state, i) => {
          updateIoTUICard(i, state);
        });
      }
    })
    .catch(e => console.error(e));
}

function updateIoTUICard(idx, state) {
  const sw = document.getElementById("iot-sw-" + idx);
  const led = document.getElementById("iot-led-" + idx);
  if (sw) sw.checked = state;
  if (led) {
    if (state) led.classList.add("active");
    else led.classList.remove("active");
  }
}

function toggleIoT(idx, state) {
  const p = new URLSearchParams();
  p.append("id", idx);
  p.append("state", state ? 1 : 0);
  fetch("/api/iot", { method: "POST", body: p })
    .then(r => r.json())
    .then(res => {
      updateIoTUICard(idx, res.state);
      showToast(`> [⚡] DEVICE #${idx + 1} ${res.state ? 'POWER ON' : 'POWER OFF'}`);
    })
    .catch(e => showToast("> [X] IOT TOGGLE FAILED", "error"));
}

function rebootDevice() {
  if (!confirm("Are you sure you want to reboot the ESP32?")) return;
  fetch("/api/reboot", { method: "POST" })
    .then(r => r.json())
    .then(res => {
      showToast("> [!] REBOOTING ESP32... RECONNECTING SOON.");
    })
    .catch(e => showToast("> [!] REBOOT COMMAND TRANSMITTED"));
}

window.onload = function() {
  loadAll();
  setInterval(loadAll, 10000);
};
</script>
</body>
</html>
)rawliteral";

WebPortal::WebPortal() : server(80), configCallback(nullptr), pomoCallback(nullptr), iotCallback(nullptr) {
    // Sensible defaults
    memset(&config, 0, sizeof(config));
    strncpy(config.wifi_ssid, "Van Le", sizeof(config.wifi_ssid));
    strncpy(config.wifi_pass, "0342833672", sizeof(config.wifi_pass));
    config.wifi_configured = true;

    config.theme = THEME_MINIMAL_BOLD; // Theme 0 default
    config.anim_enabled = true;
    config.brightness = 255;          // Boosted 1.5x default
    config.auto_brightness = true;

    strncpy(config.ntp_server, "pool.ntp.org", sizeof(config.ntp_server));
    config.timezone_hours = 7; // GMT+7
    config.timezone_minutes = 0;

    config.auto_location = true;
    strncpy(config.city, "Ho Chi Minh City", sizeof(config.city));
    strncpy(config.country, "Vietnam", sizeof(config.country));
    config.latitude = 10.8231f;
    config.longitude = 106.6297f;

    strncpy(config.active_gif, "", sizeof(config.active_gif));

    // Pomodoro defaults
    pomoState.running = false;
    pomoState.remainingSeconds = 25 * 60;
    pomoState.mode = 0;
    pomoState.completedCount = 0;

    // IoT defaults
    iotState.state[0] = false;
    iotState.state[1] = false;
    iotState.state[2] = false;
    iotState.state[3] = false;
    strncpy(iotState.name[0], "Den ban LED", sizeof(iotState.name[0]));
    strncpy(iotState.name[1], "Quat tan nhiet", sizeof(iotState.name[1]));
    strncpy(iotState.name[2], "Dieu hoa", sizeof(iotState.name[2]));
    strncpy(iotState.name[3], "Loa Lo-Fi", sizeof(iotState.name[3]));
}

void WebPortal::begin(uint16_t port) {
    // 1. Initialize LittleFS if not already mounted
    if (!LittleFS.begin(true)) {
        Serial.println("[WebPortal] LittleFS Mount Failed");
    } else {
        Serial.println("[WebPortal] LittleFS Mounted Successfully");
        ensureGifDirectory();
    }

    // 2. Load persistent config from NVS
    loadConfig();

    // 3. Setup HTTP routes
    setupRoutes();

    // 4. Start Web Server
    server.begin(port);
    Serial.printf("[WebPortal] Web server listening on port %u\n", port);
}

void WebPortal::handleClient() {
    server.handleClient();
}

void WebPortal::ensureGifDirectory() {
    if (!LittleFS.exists("/gifs")) {
        LittleFS.mkdir("/gifs");
        Serial.println("[WebPortal] Created /gifs directory on LittleFS");
    }
}

void WebPortal::loadConfig() {
    if (!prefs.begin("clock_cfg", false)) {
        Serial.println("[WebPortal] Failed to open Preferences 'clock_cfg'");
        return;
    }

    // Read saved fields with fallback to current defaults
    String ssid = prefs.getString("ssid", config.wifi_ssid);
    String pass = prefs.getString("pass", config.wifi_pass);
    if (ssid.length() == 0) {
        ssid = "Van Le";
        pass = "0342833672";
    }
    strncpy(config.wifi_ssid, ssid.c_str(), sizeof(config.wifi_ssid));
    strncpy(config.wifi_pass, pass.c_str(), sizeof(config.wifi_pass));
    config.wifi_configured = true;

    config.theme = prefs.getInt("theme", config.theme);
    if (config.theme < 0 || config.theme >= THEME_COUNT) config.theme = 0;
    config.anim_enabled = prefs.getBool("anim", config.anim_enabled);
    config.brightness = prefs.getInt("bright", config.brightness);
    config.auto_brightness = prefs.getBool("autobr", config.auto_brightness);

    String ntp = prefs.getString("ntp", config.ntp_server);
    strncpy(config.ntp_server, ntp.c_str(), sizeof(config.ntp_server));
    config.timezone_hours = prefs.getInt("tz_h", config.timezone_hours);
    config.timezone_minutes = prefs.getInt("tz_m", config.timezone_minutes);

    config.auto_location = prefs.getBool("autoloc", config.auto_location);
    String city = prefs.getString("city", config.city);
    String country = prefs.getString("country", config.country);
    strncpy(config.city, city.c_str(), sizeof(config.city));
    strncpy(config.country, country.c_str(), sizeof(config.country));
    config.latitude = prefs.getFloat("lat", config.latitude);
    config.longitude = prefs.getFloat("lon", config.longitude);

    String actGif = prefs.getString("actgif", config.active_gif);
    strncpy(config.active_gif, actGif.c_str(), sizeof(config.active_gif));

    prefs.end();
    Serial.printf("[WebPortal] Config loaded. Theme: %d, SSID: '%s', City: '%s'\n",
                  config.theme, config.wifi_ssid, config.city);
}

void WebPortal::saveConfig() {
    if (!prefs.begin("clock_cfg", false)) {
        Serial.println("[WebPortal] Failed to open Preferences for writing");
        return;
    }

    prefs.putString("ssid", config.wifi_ssid);
    prefs.putString("pass", config.wifi_pass);
    prefs.putBool("wificfg", config.wifi_configured);

    prefs.putInt("theme", config.theme);
    prefs.putBool("anim", config.anim_enabled);
    prefs.putInt("bright", config.brightness);
    prefs.putBool("autobr", config.auto_brightness);

    prefs.putString("ntp", config.ntp_server);
    prefs.putInt("tz_h", config.timezone_hours);
    prefs.putInt("tz_m", config.timezone_minutes);

    prefs.putBool("autoloc", config.auto_location);
    prefs.putString("city", config.city);
    prefs.putString("country", config.country);
    prefs.putFloat("lat", config.latitude);
    prefs.putFloat("lon", config.longitude);

    prefs.putString("actgif", config.active_gif);

    prefs.end();
    Serial.println("[WebPortal] Config saved to NVS Preferences");
}

void WebPortal::resetConfigToDefaults() {
    if (prefs.begin("clock_cfg", false)) {
        prefs.clear();
        prefs.end();
    }
    // Re-initialize config
    new (this) WebPortal();
    saveConfig();
}

void WebPortal::setWeatherInfo(float temp, int humidity, const char* condition) {
    currentTemp = temp;
    currentHumidity = humidity;
    if (condition && strlen(condition) > 0) {
        strncpy(currentCondition, condition, sizeof(currentCondition) - 1);
        currentCondition[sizeof(currentCondition) - 1] = '\0';
    }
}

void WebPortal::setCurrentTimeStr(const char* timeStr) {
    if (timeStr && strlen(timeStr) > 0) {
        strncpy(currentTimeStr, timeStr, sizeof(currentTimeStr) - 1);
        currentTimeStr[sizeof(currentTimeStr) - 1] = '\0';
    }
}

void WebPortal::setPomodoroState(bool running, int remaining, int mode, int completed) {
    pomoState.running = running;
    pomoState.remainingSeconds = remaining;
    pomoState.mode = mode;
    pomoState.completedCount = completed;
}

void WebPortal::setIoTDevice(int deviceId, bool state) {
    if (deviceId >= 0 && deviceId < 4) {
        iotState.state[deviceId] = state;
    }
}

void WebPortal::notifyConfigChanged() {
    if (configCallback) {
        configCallback(config);
    }
}

void WebPortal::setupRoutes() {
    // Root Web UI
    server.on("/", HTTP_GET, [this]() { handleRoot(); });

    // REST API endpoints
    server.on("/api/status", HTTP_GET, [this]() { handleGetStatus(); });
    server.on("/api/config", HTTP_GET, [this]() { handleGetConfig(); });
    server.on("/api/config", HTTP_POST, [this]() { handleSaveConfig(); });

    // Pomodoro API endpoints
    server.on("/api/pomo", HTTP_GET, [this]() { handleGetPomo(); });
    server.on("/api/pomo", HTTP_POST, [this]() { handlePostPomo(); });

    // IoT API endpoints
    server.on("/api/iot", HTTP_GET, [this]() { handleGetIoT(); });
    server.on("/api/iot", HTTP_POST, [this]() { handlePostIoT(); });

    // Wi-Fi
    server.on("/api/wifi", HTTP_POST, [this]() {
        if (server.hasArg("ssid")) {
            strncpy(config.wifi_ssid, server.arg("ssid").c_str(), sizeof(config.wifi_ssid));
            config.wifi_ssid[sizeof(config.wifi_ssid) - 1] = '\0';
        }
        if (server.hasArg("pass")) {
            strncpy(config.wifi_pass, server.arg("pass").c_str(), sizeof(config.wifi_pass));
            config.wifi_pass[sizeof(config.wifi_pass) - 1] = '\0';
        }
        config.wifi_configured = (strlen(config.wifi_ssid) > 0);
        saveConfig();

        server.send(200, "application/json", "{\"status\":\"ok\",\"msg\":\"WiFi credentials saved\"}");

        // Notify after sending response (reconnect is non-blocking)
        notifyConfigChanged();

        // Attempt reconnection asynchronously or via clock_net
        if (config.wifi_configured) {
            WiFi.disconnect();
            WiFi.begin(config.wifi_ssid, config.wifi_pass);
        }
    });

    server.on("/api/wifi/scan", HTTP_GET, [this]() { handleWifiScan(); });

    // GIF Manager endpoints
    server.on("/api/gifs", HTTP_GET, [this]() { handleListGifs(); });
    server.on("/api/gif/select", HTTP_POST, [this]() { handleSelectGif(); });
    server.on("/api/gif/delete", HTTP_POST, [this]() { handleDeleteGif(); });
    server.on("/api/gif/file", HTTP_GET, [this]() { handleServeGif(); });

    // Drag-and-drop file upload
    server.on("/api/gif/upload", HTTP_POST, 
        [this]() {
            if (uploadSuccess) {
                server.send(200, "application/json", "{\"status\":\"ok\",\"file\":\"" + String(config.active_gif) + "\",\"theme\":16}");
            } else {
                String err = uploadErrorMsg.length() > 0 ? uploadErrorMsg : "Upload failed";
                server.send(500, "application/json", "{\"status\":\"error\",\"message\":\"" + err + "\"}");
            }
        },
        [this]() { handleFileUpload(); }
    );

    // System maintenance
    server.on("/api/reboot", HTTP_POST, [this]() { handleReboot(); });

    // 404 handler
    server.onNotFound([this]() { handleNotFound(); });
}

void WebPortal::handleRoot() {
    // The page is ~45 KB: send it in chunks (a single send() needs a large contiguous
    // heap copy and returned an empty 200 response when allocation failed).
    server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/html", "");
    const size_t total = strlen_P(INDEX_HTML);
    const size_t CHUNK = 1024;
    char buf[CHUNK];
    for (size_t off = 0; off < total; off += CHUNK) {
        size_t n = min(CHUNK, total - off);
        memcpy_P(buf, INDEX_HTML + off, n);
        server.sendContent(buf, n);
    }
    server.sendContent("");
}

void WebPortal::handleGetStatus() {
    String json;
    json.reserve(512);

    bool wifiConnected = (WiFi.status() == WL_CONNECTED);
    String ipStr = wifiConnected ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
    int rssi = wifiConnected ? WiFi.RSSI() : 0;
    String ssid = wifiConnected ? WiFi.SSID() : "ESP32-AP";

    size_t totalBytes = LittleFS.totalBytes();
    size_t usedBytes = LittleFS.usedBytes();

    json += "{";
    json += "\"wifi\":{";
    json += "\"connected\":" + String(wifiConnected ? "true" : "false") + ",";
    json += "\"ssid\":\"" + ssid + "\",";
    json += "\"ip\":\"" + ipStr + "\",";
    json += "\"rssi\":" + String(rssi);
    json += "},";

    json += "\"system\":{";
    json += "\"heap\":" + String(ESP.getFreeHeap()) + ",";
    json += "\"lfs_used\":" + String(usedBytes) + ",";
    json += "\"lfs_total\":" + String(totalBytes) + ",";
    json += "\"time\":\"" + String(currentTimeStr) + "\",";
    json += "\"temp\":" + String(currentTemp, 1) + ",";
    json += "\"humidity\":" + String(currentHumidity) + ",";
    json += "\"condition\":\"" + String(currentCondition) + "\"";
    json += "},";

    json += "\"config\":{";
    json += "\"wifi_ssid\":\"" + String(config.wifi_ssid) + "\",";
    json += "\"theme\":" + String(config.theme) + ",";
    json += "\"anim_enabled\":" + String(config.anim_enabled ? "true" : "false") + ",";
    json += "\"brightness\":" + String(config.brightness) + ",";
    json += "\"auto_brightness\":" + String(config.auto_brightness ? "true" : "false") + ",";
    json += "\"ntp_server\":\"" + String(config.ntp_server) + "\",";
    json += "\"timezone_hours\":" + String(config.timezone_hours) + ",";
    json += "\"timezone_minutes\":" + String(config.timezone_minutes) + ",";
    json += "\"auto_location\":" + String(config.auto_location ? "true" : "false") + ",";
    json += "\"city\":\"" + String(config.city) + "\",";
    json += "\"country\":\"" + String(config.country) + "\",";
    json += "\"latitude\":" + String(config.latitude, 4) + ",";
    json += "\"longitude\":" + String(config.longitude, 4) + ",";
    json += "\"active_gif\":\"" + String(config.active_gif) + "\"";
    json += "}";

    json += "}";

    server.send(200, "application/json", json);
}

void WebPortal::handleGetConfig() {
    String json;
    json.reserve(384);

    json += "{";
    json += "\"wifi_ssid\":\"" + String(config.wifi_ssid) + "\",";
    json += "\"theme\":" + String(config.theme) + ",";
    json += "\"anim_enabled\":" + String(config.anim_enabled ? "true" : "false") + ",";
    json += "\"brightness\":" + String(config.brightness) + ",";
    json += "\"auto_brightness\":" + String(config.auto_brightness ? "true" : "false") + ",";
    json += "\"ntp_server\":\"" + String(config.ntp_server) + "\",";
    json += "\"timezone_hours\":" + String(config.timezone_hours) + ",";
    json += "\"timezone_minutes\":" + String(config.timezone_minutes) + ",";
    json += "\"auto_location\":" + String(config.auto_location ? "true" : "false") + ",";
    json += "\"city\":\"" + String(config.city) + "\",";
    json += "\"country\":\"" + String(config.country) + "\",";
    json += "\"latitude\":" + String(config.latitude, 4) + ",";
    json += "\"longitude\":" + String(config.longitude, 4) + ",";
    json += "\"active_gif\":\"" + String(config.active_gif) + "\"";
    json += "}";

    server.send(200, "application/json", json);
}

void WebPortal::handleSaveConfig() {
    bool changed = false;

    if (server.hasArg("theme")) {
        int t = server.arg("theme").toInt();
        if (t >= 0 && t < THEME_COUNT) {
            config.theme = t;
            changed = true;
        }
    }

    if (server.hasArg("anim_enabled")) {
        config.anim_enabled = (server.arg("anim_enabled") == "1" || server.arg("anim_enabled") == "true");
        changed = true;
    }

    if (server.hasArg("brightness")) {
        int b = server.arg("brightness").toInt();
        if (b >= 10 && b <= 255) {
            config.brightness = b;
            changed = true;
        }
    }

    if (server.hasArg("auto_brightness")) {
        config.auto_brightness = (server.arg("auto_brightness") == "1" || server.arg("auto_brightness") == "true");
        changed = true;
    }

    if (server.hasArg("ntp_server")) {
        String ntp = server.arg("ntp_server");
        if (ntp.length() > 0) {
            strncpy(config.ntp_server, ntp.c_str(), sizeof(config.ntp_server));
            config.ntp_server[sizeof(config.ntp_server) - 1] = '\0';
            changed = true;
        }
    }

    if (server.hasArg("timezone_hours")) {
        config.timezone_hours = server.arg("timezone_hours").toInt();
        changed = true;
    }

    if (server.hasArg("timezone_minutes")) {
        config.timezone_minutes = server.arg("timezone_minutes").toInt();
        changed = true;
    }

    if (server.hasArg("auto_location")) {
        config.auto_location = (server.arg("auto_location") == "1" || server.arg("auto_location") == "true");
        changed = true;
    }

    if (server.hasArg("city")) {
        strncpy(config.city, server.arg("city").c_str(), sizeof(config.city));
        config.city[sizeof(config.city) - 1] = '\0';
        changed = true;
    }

    if (server.hasArg("country")) {
        strncpy(config.country, server.arg("country").c_str(), sizeof(config.country));
        config.country[sizeof(config.country) - 1] = '\0';
        changed = true;
    }

    if (server.hasArg("latitude")) {
        config.latitude = server.arg("latitude").toFloat();
        changed = true;
    }

    if (server.hasArg("longitude")) {
        config.longitude = server.arg("longitude").toFloat();
        changed = true;
    }

    if (server.hasArg("active_gif")) {
        strncpy(config.active_gif, server.arg("active_gif").c_str(), sizeof(config.active_gif));
        config.active_gif[sizeof(config.active_gif) - 1] = '\0';
        changed = true;
    }

    if (changed) {
        saveConfig();
        // Send response BEFORE notifying (theme change triggers full display redraw)
        server.send(200, "application/json", "{\"status\":\"ok\",\"saved\":true}");
        server.client().flush();
        notifyConfigChanged();
    } else {
        server.send(200, "application/json", "{\"status\":\"ok\",\"saved\":false}");
    }
}

// Pomodoro Endpoints
void WebPortal::handleGetPomo() {
    // Build response JSON
    String json = "{";
    json += "\"running\":" + String(pomoState.running ? "true" : "false") + ",";
    json += "\"remaining\":" + String(pomoState.remainingSeconds) + ",";
    json += "\"mode\":" + String(pomoState.mode) + ",";
    json += "\"completed\":" + String(pomoState.completedCount);
    json += "}";
    server.send(200, "application/json", json);
    // Flush TCP buffer immediately before any blocking callback
    server.client().flush();
}

void WebPortal::handlePostPomo() {
    String action = server.hasArg("action") ? server.arg("action") : "toggle";
    int val = server.hasArg("val") ? server.arg("val").toInt() : 0;

    if (action == "start") {
        pomoState.running = true;
    } else if (action == "pause") {
        pomoState.running = false;
    } else if (action == "toggle") {
        pomoState.running = !pomoState.running;
    } else if (action == "reset") {
        pomoState.running = false;
        if (pomoState.mode == 0) pomoState.remainingSeconds = 25 * 60;
        else if (pomoState.mode == 1) pomoState.remainingSeconds = 5 * 60;
        else if (pomoState.mode == 2) pomoState.remainingSeconds = 15 * 60;
    } else if (action == "mode") {
        pomoState.mode = val;
        pomoState.running = false;
        if (val == 0) pomoState.remainingSeconds = 25 * 60;
        else if (val == 1) pomoState.remainingSeconds = 5 * 60;
        else if (val == 2) pomoState.remainingSeconds = 15 * 60;
    }

    // Send response BEFORE calling callback (display update can block >5s)
    handleGetPomo();

    if (pomoCallback) {
        pomoCallback(action.c_str(), val);
    }
}

// Smart Home IoT Endpoints
void WebPortal::handleGetIoT() {
    String json = "{\"devices\":[";
    for (int i = 0; i < 4; i++) {
        if (i > 0) json += ",";
        json += "{";
        json += "\"id\":" + String(i) + ",";
        json += "\"name\":\"" + String(iotState.name[i]) + "\",";
        json += "\"state\":" + String(iotState.state[i] ? "true" : "false");
        json += "}";
    }
    json += "]}";
    server.send(200, "application/json", json);
}

void WebPortal::handlePostIoT() {
    if (!server.hasArg("device")) {
        server.send(400, "application/json", "{\"error\":\"Missing device id\"}");
        return;
    }

    int dev = server.arg("device").toInt();
    if (dev < 0 || dev >= 4) {
        server.send(400, "application/json", "{\"error\":\"Invalid device id (0..3)\"}");
        return;
    }

    bool newState = !iotState.state[dev];
    if (server.hasArg("state")) {
        newState = (server.arg("state") == "1" || server.arg("state") == "true");
    }

    iotState.state[dev] = newState;

    // Send response BEFORE calling callback (display update can block >5s)
    String json = "{";
    json += "\"status\":\"ok\",";
    json += "\"device\":" + String(dev) + ",";
    json += "\"name\":\"" + String(iotState.name[dev]) + "\",";
    json += "\"state\":" + String(newState ? "true" : "false");
    json += "}";
    server.send(200, "application/json", json);
    server.client().flush();

    if (iotCallback) {
        iotCallback(dev, newState);
    }
}

void WebPortal::handleWifiScan() {
    int n = WiFi.scanNetworks();
    String json = "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) json += ",";
        json += "{";
        json += "\"ssid\":\"" + WiFi.SSID(i) + "\",";
        json += "\"rssi\":" + String(WiFi.RSSI(i)) + ",";
        json += "\"secure\":" + String(WiFi.encryptionType(i) != WIFI_AUTH_OPEN ? "true" : "false");
        json += "}";
    }
    json += "]";
    server.send(200, "application/json", json);
}

void WebPortal::handleListGifs() {
    String json = "[";
    bool first = true;

    auto scanDir = [&](const char* dirname) {
        File root = LittleFS.open(dirname);
        if (!root || !root.isDirectory()) return;

        File file = root.openNextFile();
        while (file) {
            String fname = file.name();
            // Match .gif files
            if (fname.endsWith(".gif") || fname.endsWith(".GIF")) {
                if (!first) json += ",";
                first = false;

                String fullPath = fname.startsWith("/") ? fname : (String(dirname) + "/" + fname);
                // Clean double slashes
                fullPath.replace("//", "/");

                String displayName = fname;
                int slashIdx = displayName.lastIndexOf('/');
                if (slashIdx >= 0) displayName = displayName.substring(slashIdx + 1);

                bool isActive = (String(config.active_gif) == fullPath || String(config.active_gif) == displayName);

                json += "{";
                json += "\"name\":\"" + displayName + "\",";
                json += "\"path\":\"" + fullPath + "\",";
                json += "\"size\":" + String(file.size()) + ",";
                json += "\"active\":" + String(isActive ? "true" : "false");
                json += "}";
            }
            file = root.openNextFile();
        }
    };

    scanDir("/gifs");
    scanDir("/");

    json += "]";
    server.send(200, "application/json", json);
}

void WebPortal::handleSelectGif() {
    if (!server.hasArg("path")) {
        server.send(400, "application/json", "{\"error\":\"Missing path\"}");
        return;
    }

    String path = server.arg("path");
    if (!path.startsWith("/")) path = "/" + path;

    if (LittleFS.exists(path)) {
        strncpy(config.active_gif, path.c_str(), sizeof(config.active_gif));
        config.active_gif[sizeof(config.active_gif) - 1] = '\0';
        config.theme = 16; // Auto-switch to Theme #17 GIF Wallpaper
        saveConfig();
        // Send HTTP response BEFORE notifying (GIF load in callback can take >5s)
        server.send(200, "application/json", "{\"status\":\"ok\",\"active_gif\":\"" + path + "\",\"theme\":16}");
        server.client().flush();
        notifyConfigChanged();
    } else {
        server.send(404, "application/json", "{\"error\":\"File does not exist on LittleFS\"}");
    }
}

void WebPortal::handleDeleteGif() {
    if (!server.hasArg("path")) {
        server.send(400, "application/json", "{\"error\":\"Missing path\"}");
        return;
    }

    String path = server.arg("path");
    if (!path.startsWith("/")) path = "/" + path;

    if (LittleFS.exists(path)) {
        LittleFS.remove(path);
        // If this was the active gif, clear it
        if (String(config.active_gif) == path) {
            config.active_gif[0] = '\0';
            saveConfig();
        }
        server.send(200, "application/json", "{\"status\":\"ok\",\"deleted\":\"" + path + "\"}");
        server.client().flush();
        // Notify after TCP flush (GIF reload can block display)
        if (String(config.active_gif).isEmpty()) {
            notifyConfigChanged();
        }
    } else {
        server.send(404, "application/json", "{\"error\":\"File not found\"}");
    }
}

void WebPortal::handleFileUpload() {
    HTTPUpload& upload = server.upload();

    if (upload.status == UPLOAD_FILE_START) {
        uploadSuccess = false;
        uploadErrorMsg = "";

        String rawName = upload.filename;
        int cut = max(rawName.lastIndexOf('/'), rawName.lastIndexOf('\\'));
        if (cut >= 0) rawName = rawName.substring(cut + 1);
        rawName.replace(" ", "_");
        rawName.replace("\"", "");
        rawName.replace("'", "");
        if (rawName.length() == 0 || (!rawName.endsWith(".gif") && !rawName.endsWith(".GIF"))) {
            rawName = "anim_" + String(millis()) + ".gif";
        }
        String filename = "/gifs/" + rawName;

        Serial.printf("[WebPortal] Starting upload: %s\n", filename.c_str());
        ensureGifDirectory();

        if (LittleFS.exists(filename)) {
            LittleFS.remove(filename);
        }

        uploadFile = LittleFS.open(filename, "w");
        if (!uploadFile) {
            uploadErrorMsg = "Failed to open LittleFS file for writing";
            Serial.println("[WebPortal] Failed to open file on LittleFS for writing");
        }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
        if (uploadFile) {
            size_t written = uploadFile.write(upload.buf, upload.currentSize);
            if (written != upload.currentSize) {
                uploadErrorMsg = "LittleFS write error (storage full?)";
                Serial.println("[WebPortal] LittleFS write error");
                uploadFile.close();
            }
        }
    } else if (upload.status == UPLOAD_FILE_END) {
        if (uploadFile) {
            uploadFile.close();
            Serial.printf("[WebPortal] Upload finished, total size: %u bytes\n", upload.totalSize);

            if (upload.totalSize > 0 && uploadErrorMsg.length() == 0) {
                uploadSuccess = true;

                String rawName = upload.filename;
                int cut = max(rawName.lastIndexOf('/'), rawName.lastIndexOf('\\'));
                if (cut >= 0) rawName = rawName.substring(cut + 1);
                rawName.replace(" ", "_");
                rawName.replace("\"", "");
                rawName.replace("'", "");
                if (rawName.length() == 0 || (!rawName.endsWith(".gif") && !rawName.endsWith(".GIF"))) {
                    rawName = "anim_" + String(millis()) + ".gif";
                }
                String filename = "/gifs/" + rawName;

                // 1. Set as active gif
                strncpy(config.active_gif, filename.c_str(), sizeof(config.active_gif) - 1);
                config.active_gif[sizeof(config.active_gif) - 1] = '\0';

                // 2. Auto-switch to Theme #17 (THEME_GIF_WALLPAPER = 16)
                config.theme = 16;
                saveConfig();
                notifyConfigChanged();
            } else {
                uploadSuccess = false;
                if (uploadErrorMsg.length() == 0) uploadErrorMsg = "Empty file received";
            }
        } else {
            uploadSuccess = false;
            if (uploadErrorMsg.length() == 0) uploadErrorMsg = "File write failed";
        }
    } else if (upload.status == UPLOAD_FILE_ABORTED) {
        if (uploadFile) {
            uploadFile.close();
        }
        uploadSuccess = false;
        uploadErrorMsg = "Upload aborted by client";
        Serial.println("[WebPortal] Upload aborted by client");
    }
}

void WebPortal::handleServeGif() {
    if (!server.hasArg("name")) {
        server.send(400, "text/plain", "Missing name parameter");
        return;
    }

    String path = server.arg("name");
    if (!path.startsWith("/")) path = "/" + path;

    if (!LittleFS.exists(path)) {
        // Try looking in /gifs
        if (!path.startsWith("/gifs/")) {
            path = "/gifs" + path;
        }
    }

    if (!LittleFS.exists(path)) {
        server.send(404, "text/plain", "GIF not found on LittleFS");
        return;
    }

    File f = LittleFS.open(path, "r");
    if (!f) {
        server.send(500, "text/plain", "Failed to open file");
        return;
    }

    server.sendHeader("Cache-Control", "public, max-age=86400");
    server.streamFile(f, "image/gif");
    f.close();
}

void WebPortal::handleReboot() {
    server.send(200, "application/json", "{\"status\":\"rebooting\"}");
    delay(500);
    // Ensure GPIO12 (MTDI strapping pin) is pulled LOW so the ROM does not set 1.8V VDD_SDIO
    pinMode(12, OUTPUT);
    digitalWrite(12, LOW);
    delay(10);
    ESP.restart();
}

void WebPortal::handleNotFound() {
    // If request starts with /gifs/, try serving file
    String uri = server.uri();
    if (uri.startsWith("/gifs/") || uri.endsWith(".gif")) {
        if (LittleFS.exists(uri)) {
            File f = LittleFS.open(uri, "r");
            if (f) {
                server.sendHeader("Cache-Control", "public, max-age=86400");
                server.streamFile(f, "image/gif");
                f.close();
                return;
            }
        }
    }
    server.send(404, "text/plain", "404 Not Found");
}
