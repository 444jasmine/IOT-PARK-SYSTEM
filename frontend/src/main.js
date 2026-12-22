
import './style.css';

// Ganti dengan IP ESP32 dari Serial Monitor
const ESP32_URL = 'http://192.168.1.10';

const servoStatus = document.getElementById('servoStatus');
const servoAngle = document.getElementById('servoAngle');
const connectionText = document.getElementById('connectionText');
const connectionDot = document.getElementById('connectionDot');
const message = document.getElementById('message');

const openBtn = document.getElementById('openBtn');
const closeBtn = document.getElementById('closeBtn');

// Memperbarui tampilan status
function updateStatus(data) {
  servoStatus.textContent = data.status;
  servoAngle.textContent = `${data.angle}°`;
}

// Mengecek koneksi ESP32
async function checkConnection() {
  try {
    const response = await fetch(
      `${ESP32_URL}/api/status`
    );

    if (!response.ok) {
      throw new Error('ESP32 tidak merespons');
    }

    const data = await response.json();

    connectionText.textContent = 'ESP32 Terhubung';
    connectionDot.classList.add('online');
    connectionDot.classList.remove('offline');

    updateStatus(data);

  } catch (error) {
    connectionText.textContent = 'ESP32 Terputus';
    connectionDot.classList.add('offline');
    connectionDot.classList.remove('online');

    servoStatus.textContent = 'Tidak tersedia';
    servoAngle.textContent = '--';
  }
}

// Mengirim perintah ke ESP32
async function controlServo(action) {
  const endpoint =
    `${ESP32_URL}/api/servo/${action}`;

  openBtn.disabled = true;
  closeBtn.disabled = true;
  message.textContent = 'Mengirim perintah...';

  try {
    const response = await fetch(endpoint, {
      method: 'POST'
    });

    if (!response.ok) {
      throw new Error('Gagal mengirim perintah');
    }

    const data = await response.json();

    updateStatus(data);

    message.textContent = data.message;
    message.className = 'success';

  } catch (error) {
    message.textContent = 'Gagal terhubung ke ESP32';
    message.className = 'error';

    await checkConnection();

  } finally {
    openBtn.disabled = false;
    closeBtn.disabled = false;
  }
}

// Event tombol
openBtn.addEventListener('click', () => {
  controlServo('open');
});

closeBtn.addEventListener('click', () => {
  controlServo('close');
});

// Cek status saat halaman dibuka
checkConnection();

// Monitoring status setiap 2 detik
setInterval(checkConnection, 2000);
