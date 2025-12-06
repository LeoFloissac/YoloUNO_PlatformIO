// ==================== WEBSOCKET ====================
var gateway = `ws://${window.location.hostname}/ws`;
var websocket;
var gaugeTemp, gaugeHumi;

window.addEventListener('load', onLoad);

function onLoad(event) {
    initWebSocket();
}

function onOpen(event) {
    console.log('Connection opened');
}

function onClose(event) {
    console.log('Connection closed');
    setTimeout(initWebSocket, 2000);
}

function initWebSocket() {
    console.log('Trying to open a WebSocket connection…');
    websocket = new WebSocket(gateway);
    websocket.onopen = onOpen;
    websocket.onclose = onClose;
    websocket.onmessage = onMessage;
}

function Send_Data(data) {
    if (websocket && websocket.readyState === WebSocket.OPEN) {
        websocket.send(data);
        console.log("📤 Sent:", data);
    } else {
        console.warn("⚠️ WebSocket not ready!");
        alert("⚠️ WebSocket not connected!");
    }
}

function onMessage(event) {
    console.log("📩 Received:", event.data);
    try {
        var data = JSON.parse(event.data);
        // Update gauges with real sensor data from ESP32
        if (data.temperature !== undefined && gaugeTemp) {
            gaugeTemp.refresh(data.temperature.toFixed(1));
        }
        if (data.humidity !== undefined && gaugeHumi) {
            gaugeHumi.refresh(data.humidity.toFixed(1));
        }

        // Handle device feedback from ESP32
        if (data.page === "device_feedback" && data.value) {
            const gpio = data.value.gpio;
            const status = data.value.status;
            updateDeviceButton(gpio, status);
        }
    } catch (e) {
        console.warn("Invalid JSON:", event.data);
    }
}


// ==================== UI NAVIGATION ====================
function showSection(id, event) {
    document.querySelectorAll('.section').forEach(sec => sec.style.display = 'none');
    document.getElementById(id).style.display = id === 'settings' ? 'flex' : 'block';
    document.querySelectorAll('.nav-item').forEach(i => i.classList.remove('active'));
    event.currentTarget.classList.add('active');
}


// ==================== HOME GAUGES ====================
window.onload = function () {
    gaugeTemp = new JustGage({
        id: "gauge_temp",
        value: 0,
        min: -10,
        max: 50,
        donut: true,
        pointer: false,
        gaugeWidthScale: 0.25,
        gaugeColor: "transparent",
        levelColorsGradient: true,
        levelColors: ["#00BCD4", "#4CAF50", "#FFC107", "#F44336"]
    });

    gaugeHumi = new JustGage({
        id: "gauge_humi",
        value: 0,
        min: 0,
        max: 100,
        donut: true,
        pointer: false,
        gaugeWidthScale: 0.25,
        gaugeColor: "transparent",
        levelColorsGradient: true,
        levelColors: ["#42A5F5", "#00BCD4", "#0288D1"]
    });

    // Gauges are now updated via WebSocket in onMessage()
};


// ==================== DEVICE FUNCTIONS ====================
function toggleDevice(gpio, name) {
    const btn = document.getElementById(gpio === 48 ? 'led1-btn' : gpio === 45 ? 'led2-btn' : null);
    const currentStatus = btn.textContent;
    const newStatus = currentStatus === 'ON' ? 'OFF' : 'ON';

    const deviceJSON = JSON.stringify({
        page: "device",
        value: {
            name: name,
            status: newStatus,
            gpio: gpio
        }
    });
    Send_Data(deviceJSON);
    // Optimistically update UI, feedback will confirm
    updateDeviceButton(gpio, newStatus);
}

function updateDeviceButton(gpio, status) {
    const btnId = gpio === 48 ? 'led1-btn' : gpio === 45 ? 'led2-btn' : null;
    const btn = document.getElementById(btnId);
    if (btn) {
        btn.textContent = status;
        if (status === 'ON') {
            btn.classList.add('on');
        } else {
            btn.classList.remove('on');
        }
    }
}


// ==================== SETTINGS FORM ====================
document.getElementById("settingsForm").addEventListener("submit", function (e) {
    e.preventDefault();

    const ssid = document.getElementById("ssid").value.trim();
    const password = document.getElementById("password").value.trim();
    const token = document.getElementById("token").value.trim();
    const server = document.getElementById("server").value.trim();
    const port = document.getElementById("port").value.trim();

    const settingsJSON = JSON.stringify({
        page: "setting",
        value: {
            ssid: ssid,
            password: password,
            token: token,
            server: server,
            port: port
        }
    });

    Send_Data(settingsJSON);
    alert("✅ Configuration sent to device!");
});
