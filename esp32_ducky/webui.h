#pragma once

const char WEB_UI[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>BLE Control</title>
<style>
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent;font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',sans-serif}
body{background:#080808;color:#e0e0e0;min-height:100vh;padding:14px 14px 80px;font-size:14px}

header{display:flex;align-items:center;justify-content:space-between;margin-bottom:16px}
.logo{font-size:15px;font-weight:700;color:#fff}
.logo span{color:#4d8dff}
.badge{font-size:11px;color:#aaa;background:#181818;padding:5px 10px;border-radius:20px;border:1px solid #222}

/* Status */
.status{background:#111;border:1px solid #1e1e1e;border-radius:12px;padding:11px 14px;display:flex;align-items:center;gap:11px;margin-bottom:18px}
.dot{width:11px;height:11px;border-radius:50%;background:#333;flex-shrink:0;position:relative}
.dot.on{background:#00e676;box-shadow:0 0 10px #00e676}
.dot.on::after{content:'';position:absolute;inset:-4px;border-radius:50%;border:2px solid #00e676;animation:pulse 1.4s ease-out infinite}
@keyframes pulse{0%{transform:scale(1);opacity:.7}100%{transform:scale(2);opacity:0}}
.status-info{flex:1;min-width:0}
.status-label{font-size:13px;font-weight:600;color:#fff}
.status-sub{font-size:11px;color:#666;margin-top:2px}

/* Section labels */
.lbl{font-size:10px;letter-spacing:1.3px;color:#444;text-transform:uppercase;margin:18px 0 8px;font-weight:700}

/* OS tabs */
.os-tabs{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-bottom:14px}
.os-tab{background:#111;border:1px solid #1e1e1e;border-radius:9px;padding:9px 4px;text-align:center;color:#666;font-size:11.5px;font-weight:600;cursor:pointer;user-select:none;transition:all .12s}
.os-tab.active{background:#1a2540;border-color:#4d8dff;color:#4d8dff}
.os-tab .ic{font-size:16px;display:block;margin-bottom:2px}

/* Payload cards */
.payloads{display:flex;flex-direction:column;gap:7px}
.pcard{background:#111;border:1px solid #1e1e1e;border-radius:11px;padding:11px 13px;cursor:pointer;display:flex;align-items:flex-start;gap:11px;user-select:none;transition:all .1s}
.pcard:active{background:#152015;border-color:#00e676;transform:scale(.985)}
.pnum{width:24px;height:24px;border-radius:7px;background:#1a1a1a;display:flex;align-items:center;justify-content:center;font-size:11px;font-weight:700;color:#555;flex-shrink:0;margin-top:2px}
.pinfo{flex:1;min-width:0}
.pname{font-size:13px;font-weight:600;color:#ddd;margin-bottom:2px}
.pdesc{font-size:11px;color:#555;line-height:1.4;margin-bottom:3px}
.ptip{font-size:10px;color:#d49a3a;font-style:italic;line-height:1.3}
.parr{font-size:14px;color:#333;margin-top:4px}

/* Quick keys grid */
.qkg{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-bottom:6px}
.qk{background:#141414;border:1px solid #222;border-radius:9px;padding:11px 4px;text-align:center;color:#bbb;font-size:12px;font-weight:600;cursor:pointer;user-select:none}
.qk:active{background:#252b3a;border-color:#4d8dff;color:#4d8dff}
.qk.wide{grid-column:span 2}

/* Combo builder */
.combo{background:#111;border:1px solid #1e1e1e;border-radius:11px;padding:13px 14px}
.mods{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-bottom:10px}
.mod{background:#141414;border:1px solid #222;border-radius:8px;padding:8px 4px;text-align:center;color:#666;font-size:11px;font-weight:700;cursor:pointer;user-select:none}
.mod.on{background:#1a2540;border-color:#4d8dff;color:#4d8dff}
.combo-row{display:flex;gap:8px;align-items:center}
.combo-row input{flex:1;background:#0d0d0d;border:1px solid #2a2a2a;border-radius:8px;padding:9px 11px;color:#fff;font-size:13px;outline:none}
.combo-row input:focus{border-color:#4d8dff}
.combo-row .hint{font-size:10px;color:#444;margin-top:6px}

/* Buttons */
.btn{background:#4d8dff;border:none;border-radius:8px;padding:10px 16px;color:#fff;font-size:13px;font-weight:700;cursor:pointer;transition:opacity .12s;white-space:nowrap}
.btn:active{opacity:.75}
.btn.full{width:100%}
.btn.green{background:#00c853}
.btn.red{background:#ff5252}

/* Inject card */
.inject{background:#111;border:1px solid #1e1e1e;border-radius:12px;padding:13px 14px}
.inject textarea{width:100%;background:#0d0d0d;border:1px solid #2a2a2a;border-radius:8px;padding:10px 12px;color:#fff;font-size:13px;outline:none;margin-bottom:9px;resize:vertical;min-height:64px;font-family:inherit}
.inject textarea:focus{border-color:#4d8dff}
.inject textarea::placeholder{color:#333}

/* Speed slider */
.speed{background:#111;border:1px solid #1e1e1e;border-radius:11px;padding:11px 14px;display:flex;align-items:center;gap:11px}
.speed label{font-size:12px;color:#888;flex-shrink:0}
.speed input{flex:1;-webkit-appearance:none;appearance:none;height:5px;background:#222;border-radius:3px;outline:none}
.speed input::-webkit-slider-thumb{-webkit-appearance:none;appearance:none;width:18px;height:18px;background:#4d8dff;border-radius:50%;cursor:pointer}
.speed-val{font-size:12px;color:#4d8dff;font-weight:700;min-width:48px;text-align:right;font-family:'SF Mono',Menlo,monospace}

/* Log */
.log{background:#0d0d0d;border:1px solid #1a1a1a;border-radius:11px;padding:10px 12px;height:110px;overflow-y:auto;font-family:'SF Mono',Menlo,monospace;font-size:11px;color:#00e676;line-height:1.55}
.log .info{color:#4d8dff}

/* Toast */
.toast{position:fixed;bottom:22px;left:50%;transform:translateX(-50%) translateY(20px);background:#00e676;color:#000;padding:9px 20px;border-radius:25px;font-size:12px;font-weight:700;opacity:0;transition:all .22s;pointer-events:none;white-space:nowrap;z-index:99}
.toast.show{opacity:1;transform:translateX(-50%) translateY(0)}
.toast.err{background:#ff5252;color:#fff}

/* Bottom nav */
.bnav{position:fixed;left:0;right:0;bottom:0;background:#0a0a0a;border-top:1px solid #1a1a1a;display:grid;grid-template-columns:repeat(4,1fr);padding:6px 0;z-index:50}
.bnav-item{text-align:center;padding:6px 0;color:#444;font-size:10px;font-weight:600;cursor:pointer;user-select:none}
.bnav-item.active{color:#4d8dff}
.bnav-item .ic{font-size:18px;display:block;margin-bottom:2px}

.tab-pane{display:none}
.tab-pane.active{display:block}
</style>
</head>
<body>

<header>
  <div class="logo">ESP32 <span>BLE</span> Control</div>
  <div class="badge" id="apName">JBL_Flip6</div>
</header>

<div class="status">
  <div class="dot" id="bleDot"></div>
  <div class="status-info">
    <div class="status-label" id="statusLabel">Waiting for BLE...</div>
    <div class="status-sub" id="statusSub">Pair JBL_Flip6 from victim's Bluetooth</div>
  </div>
</div>

<!-- TAB: PAYLOADS -->
<div class="tab-pane active" data-tab="payloads">
  <div class="lbl">Target OS</div>
  <div class="os-tabs">
    <div class="os-tab active" onclick="setOS('android',this)"><span class="ic">🤖</span>Android</div>
    <div class="os-tab" onclick="setOS('ios',this)"><span class="ic">🍎</span>iOS</div>
    <div class="os-tab" onclick="setOS('windows',this)"><span class="ic">🪟</span>Windows</div>
    <div class="os-tab" onclick="setOS('macos',this)"><span class="ic">💻</span>macOS</div>
  </div>
  <div class="lbl">Payloads</div>
  <div class="payloads" id="payloadGrid"></div>
</div>

<!-- TAB: KEYS -->
<div class="tab-pane" data-tab="keys">
  <div class="lbl">Quick Keys</div>
  <div class="qkg">
    <div class="qk wide" onclick="sendKey('enter')">↵ Enter</div>
    <div class="qk wide" onclick="sendKey('backspace')">⌫ Back</div>
    <div class="qk" onclick="sendKey('tab')">Tab</div>
    <div class="qk" onclick="sendKey('esc')">Esc</div>
    <div class="qk" onclick="sendKey('space')">Space</div>
    <div class="qk" onclick="sendKey('delete')">Del</div>
  </div>
  <div class="qkg">
    <div class="qk" onclick="sendKey('up')">↑</div>
    <div class="qk" onclick="sendKey('down')">↓</div>
    <div class="qk" onclick="sendKey('left')">←</div>
    <div class="qk" onclick="sendKey('right')">→</div>
    <div class="qk" onclick="sendKey('home')">Home</div>
    <div class="qk" onclick="sendKey('end')">End</div>
    <div class="qk" onclick="sendKey('pgup')">PgUp</div>
    <div class="qk" onclick="sendKey('pgdn')">PgDn</div>
  </div>

  <div class="lbl">Modifier Combo</div>
  <div class="combo">
    <div class="mods">
      <div class="mod" id="mCtrl"  onclick="toggleMod(this)">Ctrl</div>
      <div class="mod" id="mAlt"   onclick="toggleMod(this)">Alt</div>
      <div class="mod" id="mShift" onclick="toggleMod(this)">Shift</div>
      <div class="mod" id="mGui"   onclick="toggleMod(this)">Win/⌘</div>
    </div>
    <div class="combo-row">
      <input type="text" id="comboKey" placeholder="key (a, l, t, enter, f4...)" maxlength="12" autocomplete="off">
      <button class="btn" onclick="sendCombo()">Fire</button>
    </div>
    <div class="hint">Examples: Ctrl+L (focus URL bar), Win+R (Run), Cmd+Space (Spotlight)</div>
  </div>
</div>

<!-- TAB: CUSTOM -->
<div class="tab-pane" data-tab="custom">
  <div class="lbl">Custom Text Inject</div>
  <div class="inject">
    <textarea id="customInput" placeholder="Type anything to inject as keystrokes..."></textarea>
    <button class="btn full green" onclick="sendCustom()">⌨ Inject Text</button>
  </div>

  <div class="lbl">Type Speed</div>
  <div class="speed">
    <label>Slow</label>
    <input type="range" id="speedSlider" min="5" max="80" value="18">
    <span class="speed-val" id="speedVal">18ms</span>
  </div>
  <div style="font-size:11px;color:#444;margin-top:6px;line-height:1.4">
    Lower = faster but may drop chars. Higher = slower but reliable. ~20ms is sweet spot.
  </div>
</div>

<!-- TAB: LOG -->
<div class="tab-pane" data-tab="log">
  <div class="lbl">Execution Log</div>
  <div class="log" id="logBox">Ready.</div>
</div>

<div class="toast" id="toast"></div>

<nav class="bnav">
  <div class="bnav-item active" onclick="showTab('payloads',this)"><span class="ic">⚡</span>Payloads</div>
  <div class="bnav-item" onclick="showTab('keys',this)"><span class="ic">⌨</span>Keys</div>
  <div class="bnav-item" onclick="showTab('custom',this)"><span class="ic">✎</span>Custom</div>
  <div class="bnav-item" onclick="showTab('log',this)"><span class="ic">📋</span>Log</div>
</nav>

<script>
const PAYLOADS = {
  android:[
    {id:1, name:"Type Phishing URL → Chrome", desc:"Types demo URL + Enter into focused field",
      tip:"Setup: Open Chrome, tap address bar"},
    {id:2, name:"Search Fake APK", desc:"Types 'whatsapp gold mod apk' + Enter",
      tip:"Setup: Tap Google search bar"},
    {id:3, name:"Fake Bank Alert", desc:"Injects phishing alert text into messages",
      tip:"Setup: Open SMS / WhatsApp / Notes — tap input"},
    {id:4, name:"Demo Education Text", desc:"Injects multi-line educational message",
      tip:"Setup: Any text input focused"},
    {id:5, name:"Nav Test (ESC + Tab)", desc:"Sends Back + Tab to test navigation",
      tip:"Setup: Browser or any app"}
  ],
  ios:[
    {id:1, name:"Safari Address Bar → URL", desc:"CMD+L → type URL → Enter",
      tip:"Setup: Safari open"},
    {id:2, name:"New Safari Tab → URL", desc:"CMD+T → new tab → navigate",
      tip:"Setup: Safari open"},
    {id:3, name:"Spotlight Search", desc:"CMD+Space → search query",
      tip:"Setup: iPad recommended"},
    {id:4, name:"Inject Demo Text", desc:"Types educational message",
      tip:"Setup: Any text field"}
  ],
  windows:[
    {id:1, name:"Open URL via Run", desc:"Win+R → URL → Enter (default browser)", tip:""},
    {id:2, name:"Browser File Download", desc:"Win+R → direct .uf2 file URL → Enter", tip:""},
    {id:3, name:"Notepad Reveal", desc:"Win+R → notepad → type demo banner", tip:""},
    {id:4, name:"CMD ipconfig Demo", desc:"Win+R → cmd → ipconfig (info disclosure)", tip:""},
    {id:5, name:"PowerShell Stealth", desc:"Hidden PS → write file → open in notepad", tip:""},
    {id:6, name:"Trigger UAC Prompt", desc:"Win+R → PS RunAs (admin elevation)", tip:""}
  ],
  macos:[
    {id:1, name:"Spotlight → URL", desc:"CMD+Space → URL → Enter", tip:""},
    {id:2, name:"Open Terminal", desc:"CMD+Space → Terminal → echo demo", tip:""},
    {id:3, name:"Safari Address Bar", desc:"CMD+L → URL → Enter", tip:"Setup: Safari open"},
    {id:4, name:"Inject Demo Text", desc:"Types educational message", tip:"Setup: Any text field"}
  ]
};

let currentOS = 'android';
let bleConnected = false;

function showTab(name, el){
  document.querySelectorAll('.bnav-item').forEach(t=>t.classList.remove('active'));
  el.classList.add('active');
  document.querySelectorAll('.tab-pane').forEach(p=>p.classList.toggle('active', p.dataset.tab===name));
}

function setOS(os, el){
  currentOS = os;
  document.querySelectorAll('.os-tab').forEach(t=>t.classList.remove('active'));
  el.classList.add('active');
  renderPayloads();
  fetch('/setos?os='+os);
}

function renderPayloads(){
  document.getElementById('payloadGrid').innerHTML = PAYLOADS[currentOS].map((p,i)=>`
    <div class="pcard" onclick="fire(${p.id})">
      <div class="pnum">${i+1}</div>
      <div class="pinfo">
        <div class="pname">${p.name}</div>
        <div class="pdesc">${p.desc}</div>
        ${p.tip?`<div class="ptip">⚠ ${p.tip}</div>`:''}
      </div>
      <span class="parr">▶</span>
    </div>`).join('');
}

function fire(id){
  if(!bleConnected){ toast('BLE not connected', true); return; }
  fetch('/payload?id='+id+'&os='+currentOS)
    .then(r=>r.text()).then(t=>toast(t==='OK'?'Payload '+id+' fired':t, t!=='OK'));
}

function sendCustom(){
  const t = document.getElementById('customInput').value;
  if(!t.trim()) return;
  if(!bleConnected){ toast('BLE not connected', true); return; }
  fetch('/custom?text='+encodeURIComponent(t))
    .then(r=>r.text()).then(()=>toast('Text injected'));
}

function sendKey(k){
  if(!bleConnected){ toast('BLE not connected', true); return; }
  fetch('/key?k='+k).then(r=>r.text()).then(()=>toast(k.toUpperCase()));
}

function toggleMod(el){ el.classList.toggle('on'); }

function sendCombo(){
  const k = document.getElementById('comboKey').value.trim().toLowerCase();
  if(!k){ toast('Enter a key', true); return; }
  if(!bleConnected){ toast('BLE not connected', true); return; }
  const ctrl  = document.getElementById('mCtrl').classList.contains('on')?1:0;
  const alt   = document.getElementById('mAlt').classList.contains('on')?1:0;
  const shift = document.getElementById('mShift').classList.contains('on')?1:0;
  const gui   = document.getElementById('mGui').classList.contains('on')?1:0;
  fetch(`/combo?k=${k}&ctrl=${ctrl}&alt=${alt}&shift=${shift}&gui=${gui}`)
    .then(r=>r.text()).then(()=>{
      const mods=[ctrl&&'Ctrl',alt&&'Alt',shift&&'Shift',gui&&'Win/⌘'].filter(Boolean).join('+');
      toast(`${mods?mods+'+':''}${k}`);
    });
}

function toast(msg, err=false){
  const el=document.getElementById('toast');
  el.textContent=msg;
  el.className='toast show'+(err?' err':'');
  clearTimeout(el._t);
  el._t=setTimeout(()=>el.classList.remove('show'),2000);
}

function updateStatus(){
  fetch('/status').then(r=>r.json()).then(d=>{
    bleConnected = d.ble;
    const dot=document.getElementById('bleDot');
    const lbl=document.getElementById('statusLabel');
    const sub=document.getElementById('statusSub');
    if(d.ble){
      dot.className='dot on';
      lbl.textContent='BLE Device Connected';
      sub.textContent='Ready to fire payloads';
    } else {
      dot.className='dot';
      lbl.textContent='Waiting for BLE...';
      sub.textContent='Pair "'+(d.name||'JBL_Flip6')+'" from victim Bluetooth';
    }
    document.getElementById('apName').textContent = d.name || 'JBL_Flip6';
    const logEl=document.getElementById('logBox');
    logEl.innerHTML = d.log.split('\n').filter(Boolean).map(l=>`<div>${l}</div>`).join('');
  }).catch(()=>{});
}

// Speed slider
const slider = document.getElementById('speedSlider');
const speedVal = document.getElementById('speedVal');
slider.addEventListener('input', ()=>{
  speedVal.textContent = slider.value + 'ms';
});
slider.addEventListener('change', ()=>{
  fetch('/setspeed?ms='+slider.value).then(()=>toast('Speed: '+slider.value+'ms'));
});

renderPayloads();
updateStatus();
setInterval(updateStatus, 2000);

document.getElementById('comboKey').addEventListener('keydown', e=>{
  if(e.key==='Enter'){ e.preventDefault(); sendCombo(); }
});
</script>
</body>
</html>
)rawhtml";
