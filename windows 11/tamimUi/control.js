function toggleMenu() {
  const menu = document.getElementById('start-menu');
  menu.classList.toggle('hidden');
}

function openApp(appName) {
  alert(appName + ' ওপেন হচ্ছে... (এটি প্রোটোটাইপ)');
  document.getElementById('start-menu').classList.add('hidden');
}

function updateClock() {
  const now = new Date();
  const h = String(now.getHours()).padStart(2, '0');
  const m = String(now.getMinutes()).padStart(2, '0');
  document.getElementById('clock').textContent = h + ':' + m;
}

setInterval(updateClock, 1000);
updateClock();
