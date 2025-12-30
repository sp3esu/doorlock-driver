#ifndef WEBUI_H
#define WEBUI_H

const char WEBUI_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Card Reader System</title>
  <style>
    *, *::before, *::after { box-sizing: border-box; margin: 0; padding: 0; }

    :root {
      --background: #fafafa;
      --foreground: #0a0a0a;
      --card: #ffffff;
      --card-foreground: #0a0a0a;
      --primary: #171717;
      --primary-foreground: #fafafa;
      --secondary: #f5f5f5;
      --secondary-foreground: #171717;
      --muted: #f5f5f5;
      --muted-foreground: #737373;
      --accent: #f5f5f5;
      --accent-foreground: #171717;
      --destructive: #ef4444;
      --destructive-foreground: #fafafa;
      --border: #e5e5e5;
      --input: #e5e5e5;
      --ring: #0a0a0a;
      --radius: 0.5rem;
      --success: #22c55e;
      --warning: #f59e0b;
    }

    body {
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, "Helvetica Neue", Arial, sans-serif;
      background: var(--background);
      color: var(--foreground);
      line-height: 1.5;
      min-height: 100vh;
    }

    .container {
      max-width: 800px;
      margin: 0 auto;
      padding: 1.5rem;
    }

    header {
      margin-bottom: 2rem;
      padding-bottom: 1rem;
      border-bottom: 1px solid var(--border);
    }

    h1 {
      font-size: 1.5rem;
      font-weight: 600;
      margin-bottom: 0.25rem;
    }

    .subtitle {
      color: var(--muted-foreground);
      font-size: 0.875rem;
    }

    .card {
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: var(--radius);
      padding: 1.5rem;
      margin-bottom: 1rem;
    }

    .card-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 1rem;
    }

    .card-title {
      font-size: 1rem;
      font-weight: 600;
    }

    .badge {
      display: inline-flex;
      align-items: center;
      padding: 0.25rem 0.625rem;
      font-size: 0.75rem;
      font-weight: 500;
      border-radius: 9999px;
      background: var(--secondary);
      color: var(--secondary-foreground);
    }

    .badge.success {
      background: #dcfce7;
      color: #166534;
    }

    .badge.warning {
      background: #fef3c7;
      color: #92400e;
    }

    .badge.destructive {
      background: #fee2e2;
      color: #991b1b;
    }

    .grid {
      display: grid;
      gap: 1rem;
    }

    .grid-2 {
      grid-template-columns: repeat(2, 1fr);
    }

    @media (max-width: 600px) {
      .grid-2 { grid-template-columns: 1fr; }
    }

    .stat-card {
      background: var(--secondary);
      border-radius: var(--radius);
      padding: 1rem;
      text-align: center;
    }

    .stat-value {
      font-size: 1.5rem;
      font-weight: 700;
    }

    .stat-label {
      font-size: 0.75rem;
      color: var(--muted-foreground);
      text-transform: uppercase;
      letter-spacing: 0.05em;
    }

    .form-group {
      margin-bottom: 1rem;
    }

    label {
      display: block;
      font-size: 0.875rem;
      font-weight: 500;
      margin-bottom: 0.375rem;
    }

    input[type="text"],
    input[type="password"],
    input[type="number"] {
      width: 100%;
      padding: 0.5rem 0.75rem;
      font-size: 0.875rem;
      border: 1px solid var(--input);
      border-radius: var(--radius);
      background: var(--background);
      color: var(--foreground);
      transition: border-color 0.15s, box-shadow 0.15s;
    }

    input:focus {
      outline: none;
      border-color: var(--ring);
      box-shadow: 0 0 0 2px rgba(10, 10, 10, 0.1);
    }

    input[type="range"] {
      width: 100%;
      height: 0.5rem;
      border-radius: 9999px;
      background: var(--secondary);
      cursor: pointer;
      -webkit-appearance: none;
    }

    input[type="range"]::-webkit-slider-thumb {
      -webkit-appearance: none;
      width: 1.25rem;
      height: 1.25rem;
      border-radius: 50%;
      background: var(--primary);
      cursor: pointer;
    }

    .range-value {
      display: inline-block;
      min-width: 3rem;
      text-align: center;
      font-weight: 600;
    }

    .btn {
      display: inline-flex;
      align-items: center;
      justify-content: center;
      padding: 0.5rem 1rem;
      font-size: 0.875rem;
      font-weight: 500;
      border-radius: var(--radius);
      border: none;
      cursor: pointer;
      transition: background-color 0.15s, opacity 0.15s;
    }

    .btn:disabled {
      opacity: 0.5;
      cursor: not-allowed;
    }

    .btn-primary {
      background: var(--primary);
      color: var(--primary-foreground);
    }

    .btn-primary:hover:not(:disabled) {
      background: #262626;
    }

    .btn-secondary {
      background: var(--secondary);
      color: var(--secondary-foreground);
    }

    .btn-secondary:hover:not(:disabled) {
      background: #e5e5e5;
    }

    .btn-destructive {
      background: var(--destructive);
      color: var(--destructive-foreground);
    }

    .btn-destructive:hover:not(:disabled) {
      background: #dc2626;
    }

    .btn-success {
      background: var(--success);
      color: white;
    }

    .btn-success:hover:not(:disabled) {
      background: #16a34a;
    }

    .btn-sm {
      padding: 0.375rem 0.75rem;
      font-size: 0.75rem;
    }

    .btn-block {
      width: 100%;
    }

    .flex {
      display: flex;
    }

    .flex-between {
      justify-content: space-between;
    }

    .flex-center {
      align-items: center;
    }

    .gap-2 {
      gap: 0.5rem;
    }

    .gap-4 {
      gap: 1rem;
    }

    .mt-2 { margin-top: 0.5rem; }
    .mt-4 { margin-top: 1rem; }
    .mb-2 { margin-bottom: 0.5rem; }
    .mb-4 { margin-bottom: 1rem; }

    .text-sm { font-size: 0.875rem; }
    .text-muted { color: var(--muted-foreground); }

    table {
      width: 100%;
      border-collapse: collapse;
    }

    th, td {
      padding: 0.75rem;
      text-align: left;
      border-bottom: 1px solid var(--border);
    }

    th {
      font-size: 0.75rem;
      font-weight: 600;
      text-transform: uppercase;
      letter-spacing: 0.05em;
      color: var(--muted-foreground);
    }

    .checkbox-wrapper {
      display: flex;
      align-items: center;
      gap: 0.5rem;
    }

    input[type="checkbox"] {
      width: 1rem;
      height: 1rem;
      cursor: pointer;
      accent-color: var(--primary);
    }

    .learning-indicator {
      display: none;
      padding: 1rem;
      background: #fef3c7;
      border: 1px solid #f59e0b;
      border-radius: var(--radius);
      margin-bottom: 1rem;
    }

    .learning-indicator.active {
      display: block;
    }

    .spinner {
      display: inline-block;
      width: 1rem;
      height: 1rem;
      border: 2px solid var(--border);
      border-top-color: var(--primary);
      border-radius: 50%;
      animation: spin 0.8s linear infinite;
      margin-right: 0.5rem;
    }

    @keyframes spin {
      to { transform: rotate(360deg); }
    }

    .door-status {
      display: inline-flex;
      align-items: center;
      gap: 0.5rem;
    }

    .status-dot {
      width: 0.5rem;
      height: 0.5rem;
      border-radius: 50%;
      background: var(--muted-foreground);
    }

    .status-dot.unlocked {
      background: var(--success);
      animation: pulse 1s ease-in-out infinite;
    }

    @keyframes pulse {
      0%, 100% { opacity: 1; }
      50% { opacity: 0.5; }
    }

    .empty-state {
      text-align: center;
      padding: 2rem;
      color: var(--muted-foreground);
    }

    .toast {
      position: fixed;
      bottom: 1rem;
      right: 1rem;
      padding: 0.75rem 1rem;
      background: var(--foreground);
      color: var(--background);
      border-radius: var(--radius);
      font-size: 0.875rem;
      opacity: 0;
      transform: translateY(1rem);
      transition: opacity 0.3s, transform 0.3s;
      z-index: 1000;
    }

    .toast.show {
      opacity: 1;
      transform: translateY(0);
    }

    .toast.error {
      background: var(--destructive);
    }

    .section-title {
      font-size: 0.75rem;
      font-weight: 600;
      text-transform: uppercase;
      letter-spacing: 0.05em;
      color: var(--muted-foreground);
      margin-bottom: 0.75rem;
    }
  </style>
</head>
<body>
  <div class="container">
    <header>
      <h1>Card Reader System</h1>
      <p class="subtitle" id="statusText">Loading...</p>
    </header>

    <!-- Status Overview -->
    <div class="card">
      <div class="card-header">
        <span class="card-title">System Status</span>
        <span class="badge" id="wifiMode">--</span>
      </div>
      <div class="grid grid-2">
        <div class="stat-card">
          <div class="stat-value" id="cardCountDisplay">0</div>
          <div class="stat-label">Cards Registered</div>
        </div>
        <div class="stat-card">
          <div class="stat-value" id="ipDisplay">--</div>
          <div class="stat-label">IP Address</div>
        </div>
      </div>
    </div>

    <!-- Door Status & Control -->
    <div class="card">
      <div class="card-header">
        <span class="card-title">Door Control</span>
      </div>
      <div class="grid grid-2">
        <div>
          <div class="flex flex-between flex-center mb-2">
            <span class="door-status">
              <span class="status-dot" id="door1Dot"></span>
              Door 1
            </span>
            <span class="badge" id="door1Status">Locked</span>
          </div>
          <div class="flex flex-between flex-center gap-2 mb-4">
            <label class="text-sm text-muted" style="margin:0">Unlock time:</label>
            <input type="range" id="door1Time" min="1" max="30" value="5" style="flex:1">
            <span class="range-value"><span id="door1TimeVal">5</span>s</span>
          </div>
          <button class="btn btn-secondary btn-block btn-sm" onclick="testDoor(1)">Test Unlock</button>
        </div>
        <div>
          <div class="flex flex-between flex-center mb-2">
            <span class="door-status">
              <span class="status-dot" id="door2Dot"></span>
              Door 2
            </span>
            <span class="badge" id="door2Status">Locked</span>
          </div>
          <div class="flex flex-between flex-center gap-2 mb-4">
            <label class="text-sm text-muted" style="margin:0">Unlock time:</label>
            <input type="range" id="door2Time" min="1" max="30" value="5" style="flex:1">
            <span class="range-value"><span id="door2TimeVal">5</span>s</span>
          </div>
          <button class="btn btn-secondary btn-block btn-sm" onclick="testDoor(2)">Test Unlock</button>
        </div>
      </div>
      <button class="btn btn-primary btn-block mt-4" onclick="saveConfig()">Save Door Settings</button>
    </div>

    <!-- Learning Mode Indicator -->
    <div class="learning-indicator" id="learningIndicator">
      <div class="flex flex-center gap-2 mb-2">
        <span class="spinner"></span>
        <strong>Learning Mode Active</strong>
      </div>
      <p class="text-sm">Waiting for card on Reader <span id="learningReader">1</span>... (<span id="learningTimeout">30</span>s remaining)</p>
      <button class="btn btn-secondary btn-sm mt-2" onclick="cancelLearning()">Cancel</button>
    </div>

    <!-- Card Management -->
    <div class="card">
      <div class="card-header">
        <span class="card-title">Card Management</span>
        <span class="text-sm text-muted"><span id="cardCount">0</span>/<span id="maxCards">10</span> cards</span>
      </div>

      <div class="section-title">Learn New Card</div>
      <div class="grid grid-2 mb-4">
        <button class="btn btn-success" onclick="startLearning(1)" id="learnBtn1">Learn on Reader 1</button>
        <button class="btn btn-success" onclick="startLearning(2)" id="learnBtn2">Learn on Reader 2</button>
      </div>

      <!-- Pending Card (after learning) -->
      <div id="pendingCardSection" style="display:none" class="mb-4">
        <div class="section-title">New Card Detected</div>
        <div style="background:var(--secondary);padding:1rem;border-radius:var(--radius)">
          <p class="mb-2"><strong>Card ID:</strong> <span id="pendingCardId"></span></p>
          <div class="flex gap-2 mb-2">
            <label class="checkbox-wrapper">
              <input type="checkbox" id="pendingDoor1" checked>
              Door 1
            </label>
            <label class="checkbox-wrapper">
              <input type="checkbox" id="pendingDoor2" checked>
              Door 2
            </label>
          </div>
          <div class="flex gap-2">
            <button class="btn btn-primary" onclick="savePendingCard()">Add Card</button>
            <button class="btn btn-secondary" onclick="cancelPendingCard()">Cancel</button>
          </div>
        </div>
      </div>

      <div class="section-title">Registered Cards</div>
      <div id="cardsTable">
        <div class="empty-state">No cards registered</div>
      </div>
    </div>

    <!-- WiFi Configuration -->
    <div class="card">
      <div class="card-header">
        <span class="card-title">WiFi Configuration</span>
      </div>
      <div class="form-group">
        <label for="wifiSSID">Network Name (SSID)</label>
        <input type="text" id="wifiSSID" placeholder="Enter WiFi network name">
      </div>
      <div class="form-group">
        <label for="wifiPassword">Password</label>
        <input type="password" id="wifiPassword" placeholder="Enter WiFi password">
      </div>
      <p class="text-sm text-muted mb-4">Warning: Saving WiFi settings will reboot the device.</p>
      <button class="btn btn-primary btn-block" onclick="saveWifi()">Save & Reboot</button>
    </div>
  </div>

  <div class="toast" id="toast"></div>

  <script>
    let pollingInterval = null;
    let currentPendingCard = 0;

    // Toast notification
    function showToast(message, isError = false) {
      const toast = document.getElementById('toast');
      toast.textContent = message;
      toast.className = 'toast show' + (isError ? ' error' : '');
      setTimeout(() => toast.className = 'toast', 3000);
    }

    // API helpers
    async function api(endpoint, method = 'GET', data = null) {
      const options = { method };
      if (data) {
        options.headers = { 'Content-Type': 'application/x-www-form-urlencoded' };
        options.body = new URLSearchParams(data).toString();
      }
      const response = await fetch(endpoint, options);
      return response.json();
    }

    // Load status
    async function loadStatus() {
      try {
        const status = await api('/api/status');
        document.getElementById('statusText').textContent =
          status.apMode ? 'Setup Mode - Connect to configure WiFi' : 'Connected to ' + status.ssid;
        document.getElementById('wifiMode').textContent = status.apMode ? 'AP Mode' : 'Station';
        document.getElementById('wifiMode').className = 'badge ' + (status.apMode ? 'warning' : 'success');
        document.getElementById('cardCountDisplay').textContent = status.cardCount;
        document.getElementById('cardCount').textContent = status.cardCount;
        document.getElementById('maxCards').textContent = status.maxCards;
        document.getElementById('ipDisplay').textContent = status.ip;

        // Door times
        document.getElementById('door1Time').value = status.door1Time;
        document.getElementById('door1TimeVal').textContent = status.door1Time;
        document.getElementById('door2Time').value = status.door2Time;
        document.getElementById('door2TimeVal').textContent = status.door2Time;

        // Door status
        updateDoorStatus(1, status.door1Unlocked);
        updateDoorStatus(2, status.door2Unlocked);
      } catch (e) {
        console.error('Failed to load status:', e);
      }
    }

    function updateDoorStatus(door, unlocked) {
      const dot = document.getElementById('door' + door + 'Dot');
      const badge = document.getElementById('door' + door + 'Status');
      dot.className = 'status-dot' + (unlocked ? ' unlocked' : '');
      badge.textContent = unlocked ? 'Unlocked' : 'Locked';
      badge.className = 'badge ' + (unlocked ? 'success' : '');
    }

    // Load cards
    async function loadCards() {
      try {
        const cards = await api('/api/cards');
        const container = document.getElementById('cardsTable');

        if (cards.length === 0) {
          container.innerHTML = '<div class="empty-state">No cards registered</div>';
          return;
        }

        let html = '<table><thead><tr><th>Card ID</th><th>Door 1</th><th>Door 2</th><th></th></tr></thead><tbody>';
        for (const card of cards) {
          html += '<tr>';
          html += '<td>' + card.id + '</td>';
          html += '<td><input type="checkbox" ' + (card.door1 ? 'checked' : '') + ' onchange="updateCard(' + card.id + ', this.checked, ' + card.door2 + ')"></td>';
          html += '<td><input type="checkbox" ' + (card.door2 ? 'checked' : '') + ' onchange="updateCard(' + card.id + ', ' + card.door1 + ', this.checked)"></td>';
          html += '<td><button class="btn btn-destructive btn-sm" onclick="deleteCard(' + card.id + ')">Delete</button></td>';
          html += '</tr>';
        }
        html += '</tbody></table>';
        container.innerHTML = html;
      } catch (e) {
        console.error('Failed to load cards:', e);
      }
    }

    // Door time sliders
    document.getElementById('door1Time').addEventListener('input', function() {
      document.getElementById('door1TimeVal').textContent = this.value;
    });
    document.getElementById('door2Time').addEventListener('input', function() {
      document.getElementById('door2TimeVal').textContent = this.value;
    });

    // Save config
    async function saveConfig() {
      try {
        await api('/api/config', 'POST', {
          door1Time: document.getElementById('door1Time').value,
          door2Time: document.getElementById('door2Time').value
        });
        showToast('Settings saved');
      } catch (e) {
        showToast('Failed to save settings', true);
      }
    }

    // Test door
    async function testDoor(door) {
      try {
        await api('/api/test/door' + door, 'POST');
        showToast('Door ' + door + ' unlocked');
        setTimeout(loadStatus, 500);
      } catch (e) {
        showToast('Failed to test door', true);
      }
    }

    // Learning mode
    async function startLearning(reader) {
      try {
        await api('/api/learn/' + reader, 'POST');
        document.getElementById('learningIndicator').className = 'learning-indicator active';
        document.getElementById('learningReader').textContent = reader;
        document.getElementById('learnBtn1').disabled = true;
        document.getElementById('learnBtn2').disabled = true;

        // Start polling
        pollingInterval = setInterval(pollLearningStatus, 1000);
      } catch (e) {
        showToast('Failed to start learning mode', true);
      }
    }

    async function pollLearningStatus() {
      try {
        const status = await api('/api/learn/status');
        document.getElementById('learningTimeout').textContent = status.timeoutRemaining;

        if (status.pendingCardId > 0) {
          // Card detected!
          stopPolling();
          currentPendingCard = status.pendingCardId;
          document.getElementById('pendingCardId').textContent = status.pendingCardId;
          document.getElementById('pendingCardSection').style.display = 'block';
          document.getElementById('pendingDoor1').checked = true;
          document.getElementById('pendingDoor2').checked = true;
          showToast('Card detected!');
        } else if (!status.active) {
          // Timeout or cancelled
          stopPolling();
          showToast('Learning mode ended');
        }
      } catch (e) {
        stopPolling();
      }
    }

    function stopPolling() {
      if (pollingInterval) {
        clearInterval(pollingInterval);
        pollingInterval = null;
      }
      document.getElementById('learningIndicator').className = 'learning-indicator';
      document.getElementById('learnBtn1').disabled = false;
      document.getElementById('learnBtn2').disabled = false;
    }

    async function cancelLearning() {
      try {
        await api('/api/learn/cancel', 'POST');
        stopPolling();
        showToast('Learning cancelled');
      } catch (e) {
        showToast('Failed to cancel', true);
      }
    }

    // Pending card
    async function savePendingCard() {
      try {
        await api('/api/cards', 'POST', {
          id: currentPendingCard,
          door1: document.getElementById('pendingDoor1').checked,
          door2: document.getElementById('pendingDoor2').checked
        });
        document.getElementById('pendingCardSection').style.display = 'none';
        currentPendingCard = 0;
        showToast('Card added');
        loadCards();
        loadStatus();
      } catch (e) {
        showToast('Failed to add card', true);
      }
    }

    function cancelPendingCard() {
      document.getElementById('pendingCardSection').style.display = 'none';
      currentPendingCard = 0;
    }

    // Card management
    async function updateCard(id, door1, door2) {
      try {
        await api('/api/cards', 'POST', { id, door1, door2 });
        showToast('Card updated');
      } catch (e) {
        showToast('Failed to update card', true);
        loadCards();
      }
    }

    async function deleteCard(id) {
      if (!confirm('Delete this card?')) return;
      try {
        await api('/api/cards', 'DELETE', { id });
        showToast('Card deleted');
        loadCards();
        loadStatus();
      } catch (e) {
        showToast('Failed to delete card', true);
      }
    }

    // WiFi
    async function saveWifi() {
      const ssid = document.getElementById('wifiSSID').value;
      const password = document.getElementById('wifiPassword').value;

      if (!ssid) {
        showToast('Please enter network name', true);
        return;
      }

      if (!confirm('Save WiFi settings and reboot?')) return;

      try {
        await api('/api/wifi', 'POST', { ssid, password });
        showToast('Rebooting...');
      } catch (e) {
        showToast('Failed to save WiFi', true);
      }
    }

    // Initial load
    loadStatus();
    loadCards();

    // Refresh status every 5 seconds
    setInterval(loadStatus, 5000);
  </script>
</body>
</html>
)rawliteral";

#endif // WEBUI_H
