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

    /* Toggle Switch */
    .toggle-wrapper {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 0.75rem;
      margin-bottom: 0.75rem;
    }

    .toggle-label {
      font-size: 0.875rem;
      font-weight: 500;
      color: var(--foreground);
    }

    .toggle-sublabel {
      font-size: 0.75rem;
      color: var(--muted-foreground);
      margin-left: 0.5rem;
    }

    .toggle {
      position: relative;
      width: 3rem;
      height: 1.5rem;
      flex-shrink: 0;
    }

    .toggle input {
      opacity: 0;
      width: 0;
      height: 0;
    }

    .toggle-slider {
      position: absolute;
      cursor: pointer;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      background-color: var(--muted);
      border: 1px solid var(--border);
      transition: 0.2s;
      border-radius: 9999px;
    }

    .toggle-slider:before {
      position: absolute;
      content: "";
      height: 1rem;
      width: 1rem;
      left: 0.2rem;
      bottom: 0.19rem;
      background-color: white;
      transition: 0.2s;
      border-radius: 50%;
      box-shadow: 0 1px 3px rgba(0,0,0,0.2);
    }

    .toggle input:checked + .toggle-slider {
      background-color: var(--primary);
      border-color: var(--primary);
    }

    .toggle input:checked + .toggle-slider:before {
      transform: translateX(1.5rem);
    }

    .toggle input:focus + .toggle-slider {
      box-shadow: 0 0 0 2px rgba(10, 10, 10, 0.1);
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

    .lang-select {
      padding: 0.25rem 0.5rem;
      font-size: 0.75rem;
      border: 1px solid var(--border);
      border-radius: var(--radius);
      background: var(--background);
      color: var(--foreground);
      cursor: pointer;
    }

    .header-row {
      display: flex;
      justify-content: space-between;
      align-items: flex-start;
    }

    .log-granted {
      background-color: rgba(34, 197, 94, 0.1);
    }

    .log-denied {
      background-color: rgba(239, 68, 68, 0.1);
    }

    .log-timestamp {
      font-family: monospace;
      font-size: 0.75rem;
      color: var(--muted-foreground);
    }

    .log-card-id {
      font-family: monospace;
      font-weight: 600;
    }

    .card.editing {
      border-color: var(--warning);
      box-shadow: 0 0 0 2px rgba(245, 158, 11, 0.2);
      background: #fffbeb;
    }

    .card.view-mode .door-settings-input,
    .card.view-mode input[type="range"],
    .card.view-mode .toggle,
    .card.view-mode .form-group input,
    .card.view-mode .toggle-wrapper {
      opacity: 0.6;
      pointer-events: none;
    }

    .card.view-mode .btn-secondary.btn-block {
      opacity: 0.5;
      pointer-events: none;
    }

    .card.view-mode input[type="range"]::-webkit-slider-thumb {
      background: #999;
    }

    .card.view-mode .toggle-slider {
      background-color: #d5d5d5;
      border-color: #ccc;
    }

    .card.view-mode .toggle input:checked + .toggle-slider {
      background-color: #999;
      border-color: #888;
    }

    .loading-indicator {
      display: inline-flex;
      align-items: center;
      gap: 0.5rem;
      font-size: 0.875rem;
      color: var(--muted-foreground);
    }

    .flex-wrap {
      flex-wrap: wrap;
    }

    select.filter-select {
      padding: 0.5rem;
      border: 1px solid var(--border);
      border-radius: var(--radius);
      background: var(--background);
      color: var(--foreground);
      font-size: 0.875rem;
      cursor: pointer;
    }
  </style>
</head>
<body>
  <div class="container">
    <header>
      <div class="header-row">
        <div>
          <h1 data-i18n="title">System Czytnika Kart</h1>
          <p class="subtitle" id="statusText" data-i18n="statusLoading">Ładowanie...</p>
        </div>
        <select id="langSelect" class="lang-select" onchange="setLanguage(this.value)">
          <option value="pl">Polski</option>
          <option value="en">English</option>
        </select>
      </div>
    </header>

    <!-- Learning Mode Indicator -->
    <div class="learning-indicator" id="learningIndicator">
      <div class="flex flex-center gap-2 mb-2">
        <span class="spinner"></span>
        <strong data-i18n="learningModeActive">Tryb Uczenia Aktywny</strong>
      </div>
      <p class="text-sm"><span data-i18n="waitingForCard">Oczekiwanie na kartę przy czytniku</span> <span id="learningReader">1</span>... (<span id="learningTimeout">30</span>s <span data-i18n="remaining">pozostało</span>)</p>
      <button class="btn btn-secondary btn-sm mt-2" onclick="cancelLearning()" data-i18n="cancel">Anuluj</button>
    </div>

    <!-- Card Management -->
    <div class="card">
      <div class="card-header">
        <span class="card-title" data-i18n="cardManagement">Zarządzanie Kartami</span>
        <span class="text-sm text-muted"><span id="cardCount">0</span>/<span id="maxCards">10</span> <span data-i18n="cards">kart</span></span>
      </div>

      <div class="section-title" data-i18n="learnNewCard">Dodaj Nową Kartę</div>
      <div class="grid grid-2 mb-4">
        <button class="btn btn-success" onclick="startLearning(1)" id="learnBtn1" data-i18n="learnOnReader1">Dodaj przy Czytniku 1</button>
        <button class="btn btn-success" onclick="startLearning(2)" id="learnBtn2" data-i18n="learnOnReader2">Dodaj przy Czytniku 2</button>
      </div>

      <!-- Pending Card (after learning) -->
      <div id="pendingCardSection" style="display:none" class="mb-4">
        <div class="section-title" data-i18n="newCardDetected">Wykryto Nową Kartę</div>
        <div style="background:var(--secondary);padding:1rem;border-radius:var(--radius)">
          <p class="mb-2"><strong data-i18n="cardId">ID Karty:</strong> <span id="pendingCardId"></span></p>
          <div class="form-group mb-2">
            <label for="pendingName" data-i18n="name">Nazwa</label>
            <input type="text" id="pendingName" maxlength="7" pattern="[A-Za-z0-9 _-]*" data-i18n-placeholder="enterName" placeholder="Nazwa (max 7 znaków)" oninput="this.value = this.value.replace(/[^A-Za-z0-9 _-]/g, '')">
          </div>
          <div class="flex gap-2 mb-2">
            <label class="checkbox-wrapper">
              <input type="checkbox" id="pendingDoor1" checked>
              <span id="pendingDoor1Label">Drzwi 1</span>
            </label>
            <label class="checkbox-wrapper">
              <input type="checkbox" id="pendingDoor2" checked>
              <span id="pendingDoor2Label">Drzwi 2</span>
            </label>
          </div>
          <div class="flex gap-2">
            <button class="btn btn-primary" onclick="savePendingCard()" data-i18n="addCard">Dodaj Kartę</button>
            <button class="btn btn-secondary" onclick="cancelPendingCard()" data-i18n="cancel">Anuluj</button>
          </div>
        </div>
      </div>

      <div class="section-title" data-i18n="registeredCards">Zarejestrowane Karty</div>
      <div id="cardsTable">
        <div class="empty-state" data-i18n="noCardsRegistered">Brak zarejestrowanych kart</div>
      </div>
    </div>

    <!-- Status Overview -->
    <div class="card">
      <div class="card-header">
        <span class="card-title" data-i18n="systemStatus">Status Systemu</span>
        <span class="badge" id="wifiMode">--</span>
      </div>
      <div class="grid grid-2">
        <div class="stat-card">
          <div class="stat-value" id="cardCountDisplay">0</div>
          <div class="stat-label" data-i18n="cardsRegistered">Zarejestrowane Karty</div>
        </div>
        <div class="stat-card">
          <div class="stat-value" id="ipDisplay">--</div>
          <div class="stat-label" data-i18n="ipAddress">Adres IP</div>
        </div>
      </div>
    </div>

    <!-- Door Status & Control -->
    <div class="card view-mode" id="doorControlCard">
      <div class="card-header">
        <span class="card-title" data-i18n="doorControl">Sterowanie Drzwiami</span>
      </div>
      <div class="grid grid-2">
        <div>
          <div class="flex flex-between flex-center mb-2">
            <span class="door-status">
              <span class="status-dot" id="door1Dot"></span>
              <span id="door1NameDisplay">Door 1</span>
            </span>
            <span class="badge" id="door1Status" data-i18n="locked">Zamknięte</span>
          </div>
          <div class="form-group mb-2">
            <label for="door1Name" data-i18n="doorName">Nazwa drzwi</label>
            <input type="text" id="door1Name" maxlength="24" data-i18n-placeholder="enterDoorName" placeholder="Wprowadź nazwę (max 24 znaki)" oninput="validateDoorName(this)">
          </div>
          <div class="toggle-wrapper">
            <span>
              <span class="toggle-label" data-i18n="relayType">Typ przekaźnika</span>
              <span class="toggle-sublabel" id="door1RelayLabel">LOW</span>
            </span>
            <label class="toggle">
              <input type="checkbox" id="door1OpenHigh">
              <span class="toggle-slider"></span>
            </label>
          </div>
          <div class="flex flex-between flex-center gap-2 mb-4">
            <label class="text-sm text-muted" style="margin:0" data-i18n="unlockTime">Czas otwarcia:</label>
            <input type="range" id="door1Time" min="1" max="30" value="5" style="flex:1">
            <span class="range-value"><span id="door1TimeVal">5</span>s</span>
          </div>
          <button class="btn btn-secondary btn-block btn-sm" onclick="testDoor(1)" data-i18n="testUnlock">Test Otwarcia</button>
        </div>
        <div>
          <div class="flex flex-between flex-center mb-2">
            <span class="door-status">
              <span class="status-dot" id="door2Dot"></span>
              <span id="door2NameDisplay">Door 2</span>
            </span>
            <span class="badge" id="door2Status" data-i18n="locked">Zamknięte</span>
          </div>
          <div class="form-group mb-2">
            <label for="door2Name" data-i18n="doorName">Nazwa drzwi</label>
            <input type="text" id="door2Name" maxlength="24" data-i18n-placeholder="enterDoorName" placeholder="Wprowadź nazwę (max 24 znaki)" oninput="validateDoorName(this)">
          </div>
          <div class="toggle-wrapper">
            <span>
              <span class="toggle-label" data-i18n="relayType">Typ przekaźnika</span>
              <span class="toggle-sublabel" id="door2RelayLabel">LOW</span>
            </span>
            <label class="toggle">
              <input type="checkbox" id="door2OpenHigh">
              <span class="toggle-slider"></span>
            </label>
          </div>
          <div class="flex flex-between flex-center gap-2 mb-4">
            <label class="text-sm text-muted" style="margin:0" data-i18n="unlockTime">Czas otwarcia:</label>
            <input type="range" id="door2Time" min="1" max="30" value="5" style="flex:1">
            <span class="range-value"><span id="door2TimeVal">5</span>s</span>
          </div>
          <button class="btn btn-secondary btn-block btn-sm" onclick="testDoor(2)" data-i18n="testUnlock">Test Otwarcia</button>
        </div>
      </div>
      <div class="flex gap-2 mt-4" id="doorSettingsButtons">
        <button class="btn btn-secondary" id="editDoorBtn" onclick="enterEditMode()" data-i18n="edit">Edytuj</button>
        <button class="btn btn-primary" id="saveDoorBtn" onclick="saveConfig()" style="display:none" data-i18n="saveDoorSettings">Zapisz Ustawienia</button>
        <button class="btn btn-secondary" id="cancelDoorBtn" onclick="cancelEditMode()" style="display:none" data-i18n="cancel">Anuluj</button>
      </div>
    </div>

    <!-- WiFi Configuration -->
    <div class="card">
      <div class="card-header">
        <span class="card-title" data-i18n="wifiConfiguration">Konfiguracja WiFi</span>
      </div>
      <div class="form-group">
        <label for="wifiSSID" data-i18n="networkName">Nazwa Sieci (SSID)</label>
        <input type="text" id="wifiSSID" data-i18n-placeholder="enterNetworkName" placeholder="Wprowadź nazwę sieci WiFi">
      </div>
      <div class="form-group">
        <label for="wifiPassword" data-i18n="password">Hasło</label>
        <input type="password" id="wifiPassword" data-i18n-placeholder="enterPassword" placeholder="Wprowadź hasło WiFi">
      </div>
      <p class="text-sm text-muted mb-4" data-i18n="wifiWarning">Uwaga: Zapisanie ustawień WiFi spowoduje restart urządzenia.</p>
      <button class="btn btn-primary btn-block" onclick="saveWifi()" data-i18n="saveAndReboot">Zapisz i Uruchom Ponownie</button>
    </div>

    <!-- Access Logs -->
    <div class="card">
      <div class="card-header">
        <span class="card-title" data-i18n="accessLogs">Dziennik Dostępu</span>
        <span class="badge" id="logCount">0 <span data-i18n="entries">wpisów</span></span>
      </div>

      <div class="grid grid-2 mb-4">
        <div class="stat-card">
          <div class="stat-value" id="logEntryCount">0</div>
          <div class="stat-label" data-i18n="totalEntries">Wszystkich Wpisów</div>
        </div>
        <div class="stat-card">
          <div class="stat-value" id="logFileSize">0 KB</div>
          <div class="stat-label" data-i18n="logFileSize">Rozmiar Pliku</div>
        </div>
      </div>

      <div class="section-title" data-i18n="filters">Filtry</div>
      <div class="grid grid-2 mb-4">
        <div class="form-group" style="margin-bottom:0">
          <label for="filterDoor" data-i18n="filterByDoor">Filtruj po drzwiach</label>
          <select id="filterDoor" class="filter-select" style="width:100%">
            <option value="" data-i18n="allDoors">Wszystkie drzwi</option>
            <option value="1">Drzwi 1</option>
            <option value="2">Drzwi 2</option>
          </select>
        </div>
        <div class="form-group" style="margin-bottom:0">
          <label for="filterResult" data-i18n="filterByResult">Filtruj po wyniku</label>
          <select id="filterResult" class="filter-select" style="width:100%">
            <option value="" data-i18n="allResults">Wszystkie wyniki</option>
            <option value="true" data-i18n="granted">Przyznany</option>
            <option value="false" data-i18n="denied">Odmówiony</option>
          </select>
        </div>
      </div>

      <div class="flex flex-between flex-center flex-wrap gap-2 mb-4">
        <div class="flex gap-2 flex-center flex-wrap">
          <label for="logLimit" class="text-sm" data-i18n="showEntries">Pokaż wpisów:</label>
          <select id="logLimit" class="filter-select">
            <option value="50">50</option>
            <option value="100">100</option>
            <option value="200">200</option>
          </select>
          <label class="checkbox-wrapper">
            <input type="checkbox" id="logAutoRefresh">
            <span class="text-sm" data-i18n="autoRefresh">Auto-odświeżanie (3s)</span>
          </label>
        </div>
        <div class="flex gap-2">
          <button class="btn btn-secondary btn-sm" onclick="loadLogs()" id="refreshLogsBtn" data-i18n="refresh">Odśwież</button>
          <button class="btn btn-destructive btn-sm" onclick="clearLogs()" data-i18n="clearLogs">Wyczyść Logi</button>
        </div>
      </div>

      <div id="logsLoading" class="loading-indicator mb-2" style="display:none">
        <span class="spinner"></span>
        <span data-i18n="loading">Ładowanie...</span>
      </div>

      <div class="section-title" data-i18n="recentEntries">Ostatnie Wpisy</div>
      <div id="logsTable">
        <div class="empty-state" data-i18n="noLogsYet">Brak wpisów w dzienniku</div>
      </div>
    </div>
  </div>

  <div class="toast" id="toast"></div>

  <script>
    // Translation system
    const translations = {
      pl: {
        title: "System Czytnika Kart",
        statusLoading: "Ładowanie...",
        systemStatus: "Status Systemu",
        cardsRegistered: "Zarejestrowane Karty",
        ipAddress: "Adres IP",
        doorControl: "Sterowanie Drzwiami",
        door1: "Drzwi 1",
        door2: "Drzwi 2",
        doorName: "Nazwa drzwi",
        enterDoorName: "Wprowadź nazwę (max 24 znaki)",
        invalidDoorName: "Nieprawidłowa nazwa (tylko litery, cyfry, spacje, _ -)",
        locked: "Zamknięte",
        unlocked: "Otwarte",
        unlockTime: "Czas otwarcia:",
        relayType: "Typ przekaźnika",
        relayActiveHigh: "Aktywny HIGH",
        relayActiveLow: "Aktywny LOW",
        testUnlock: "Test Otwarcia",
        saveDoorSettings: "Zapisz Ustawienia Drzwi",
        learningModeActive: "Tryb Uczenia Aktywny",
        waitingForCard: "Oczekiwanie na kartę przy czytniku",
        remaining: "pozostało",
        cancel: "Anuluj",
        cardManagement: "Zarządzanie Kartami",
        cards: "kart",
        learnNewCard: "Dodaj Nową Kartę",
        learnOnReader1: "Dodaj przy Czytniku 1",
        learnOnReader2: "Dodaj przy Czytniku 2",
        newCardDetected: "Wykryto Nową Kartę",
        cardId: "ID Karty:",
        name: "Nazwa",
        enterName: "Nazwa (max 7 znaków)",
        addCard: "Dodaj Kartę",
        registeredCards: "Zarejestrowane Karty",
        noCardsRegistered: "Brak zarejestrowanych kart",
        delete: "Usuń",
        wifiConfiguration: "Konfiguracja WiFi",
        networkName: "Nazwa Sieci (SSID)",
        enterNetworkName: "Wprowadź nazwę sieci WiFi",
        password: "Hasło",
        enterPassword: "Wprowadź hasło WiFi",
        wifiWarning: "Uwaga: Zapisanie ustawień WiFi spowoduje restart urządzenia.",
        saveAndReboot: "Zapisz i Uruchom Ponownie",
        settingsSaved: "Ustawienia zapisane",
        failedToSave: "Nie udało się zapisać ustawień",
        doorUnlocked: "otwarte",
        failedToTestDoor: "Nie udało się otworzyć drzwi",
        failedToStartLearning: "Nie udało się uruchomić trybu uczenia",
        cardDetected: "Wykryto kartę!",
        learningEnded: "Tryb uczenia zakończony",
        learningCancelled: "Uczenie anulowane",
        failedToCancel: "Nie udało się anulować",
        cardAdded: "Karta dodana",
        failedToAddCard: "Nie udało się dodać karty",
        cardUpdated: "Karta zaktualizowana",
        failedToUpdateCard: "Nie udało się zaktualizować karty",
        cardDeleted: "Karta usunięta",
        failedToDeleteCard: "Nie udało się usunąć karty",
        enterNetworkNameError: "Wprowadź nazwę sieci",
        saveWifiConfirm: "Zapisać ustawienia WiFi i uruchomić ponownie?",
        rebooting: "Restartowanie...",
        failedToSaveWifi: "Nie udało się zapisać WiFi",
        deleteCardConfirm: "Usunąć tę kartę?",
        setupMode: "Tryb Konfiguracji - Połącz się, aby skonfigurować WiFi",
        connectedTo: "Połączono z",
        apMode: "Tryb AP",
        station: "Połączony",
        accessLogs: "Dziennik Dostępu",
        entries: "wpisów",
        totalEntries: "Wszystkich Wpisów",
        logFileSize: "Rozmiar Pliku",
        filters: "Filtry",
        filterByDoor: "Filtruj po drzwiach",
        filterByResult: "Filtruj po wyniku",
        allDoors: "Wszystkie drzwi",
        allResults: "Wszystkie wyniki",
        granted: "Przyznany",
        denied: "Odmówiony",
        refresh: "Odśwież",
        clearLogs: "Wyczyść Logi",
        recentEntries: "Ostatnie Wpisy",
        noLogsYet: "Brak wpisów w dzienniku",
        timestamp: "Data i czas",
        result: "Wynik",
        clearLogsConfirm: "Czy na pewno wyczyścić wszystkie logi?",
        logsCleared: "Logi wyczyszczone",
        failedToClearLogs: "Nie udało się wyczyścić logów",
        edit: "Edytuj",
        discardChanges: "Masz niezapisane zmiany. Odrzucić?",
        showEntries: "Pokaż wpisów:",
        autoRefresh: "Auto-odświeżanie (3s)",
        loading: "Ładowanie..."
      },
      en: {
        title: "Card Reader System",
        statusLoading: "Loading...",
        systemStatus: "System Status",
        cardsRegistered: "Cards Registered",
        ipAddress: "IP Address",
        doorControl: "Door Control",
        door1: "Door 1",
        door2: "Door 2",
        doorName: "Door Name",
        enterDoorName: "Enter name (max 24 chars)",
        invalidDoorName: "Invalid name (only letters, numbers, spaces, _ -)",
        locked: "Locked",
        unlocked: "Unlocked",
        unlockTime: "Unlock time:",
        relayType: "Relay Type",
        relayActiveHigh: "Active HIGH",
        relayActiveLow: "Active LOW",
        testUnlock: "Test Unlock",
        saveDoorSettings: "Save Door Settings",
        learningModeActive: "Learning Mode Active",
        waitingForCard: "Waiting for card on Reader",
        remaining: "remaining",
        cancel: "Cancel",
        cardManagement: "Card Management",
        cards: "cards",
        learnNewCard: "Learn New Card",
        learnOnReader1: "Learn on Reader 1",
        learnOnReader2: "Learn on Reader 2",
        newCardDetected: "New Card Detected",
        cardId: "Card ID:",
        name: "Name",
        enterName: "Name (max 7 chars)",
        addCard: "Add Card",
        registeredCards: "Registered Cards",
        noCardsRegistered: "No cards registered",
        delete: "Delete",
        wifiConfiguration: "WiFi Configuration",
        networkName: "Network Name (SSID)",
        enterNetworkName: "Enter WiFi network name",
        password: "Password",
        enterPassword: "Enter WiFi password",
        wifiWarning: "Warning: Saving WiFi settings will reboot the device.",
        saveAndReboot: "Save & Reboot",
        settingsSaved: "Settings saved",
        failedToSave: "Failed to save settings",
        doorUnlocked: "unlocked",
        failedToTestDoor: "Failed to test door",
        failedToStartLearning: "Failed to start learning mode",
        cardDetected: "Card detected!",
        learningEnded: "Learning mode ended",
        learningCancelled: "Learning cancelled",
        failedToCancel: "Failed to cancel",
        cardAdded: "Card added",
        failedToAddCard: "Failed to add card",
        cardUpdated: "Card updated",
        failedToUpdateCard: "Failed to update card",
        cardDeleted: "Card deleted",
        failedToDeleteCard: "Failed to delete card",
        enterNetworkNameError: "Please enter network name",
        saveWifiConfirm: "Save WiFi settings and reboot?",
        rebooting: "Rebooting...",
        failedToSaveWifi: "Failed to save WiFi",
        deleteCardConfirm: "Delete this card?",
        setupMode: "Setup Mode - Connect to configure WiFi",
        connectedTo: "Connected to",
        apMode: "AP Mode",
        station: "Station",
        accessLogs: "Access Logs",
        entries: "entries",
        totalEntries: "Total Entries",
        logFileSize: "Log File Size",
        filters: "Filters",
        filterByDoor: "Filter by door",
        filterByResult: "Filter by result",
        allDoors: "All doors",
        allResults: "All results",
        granted: "Granted",
        denied: "Denied",
        refresh: "Refresh",
        clearLogs: "Clear Logs",
        recentEntries: "Recent Entries",
        noLogsYet: "No log entries yet",
        timestamp: "Timestamp",
        result: "Result",
        clearLogsConfirm: "Are you sure you want to clear all logs?",
        logsCleared: "Logs cleared",
        failedToClearLogs: "Failed to clear logs",
        edit: "Edit",
        discardChanges: "You have unsaved changes. Discard?",
        showEntries: "Show entries:",
        autoRefresh: "Auto-refresh (3s)",
        loading: "Loading..."
      }
    };

    let currentLang = localStorage.getItem('lang') || 'pl';

    function t(key) {
      return translations[currentLang][key] || translations['en'][key] || key;
    }

    function setLanguage(lang) {
      currentLang = lang;
      localStorage.setItem('lang', lang);
      document.getElementById('langSelect').value = lang;
      applyTranslations();
      loadCards();
    }

    function applyTranslations() {
      document.querySelectorAll('[data-i18n]').forEach(el => {
        el.textContent = t(el.dataset.i18n);
      });
      document.querySelectorAll('[data-i18n-placeholder]').forEach(el => {
        el.placeholder = t(el.dataset.i18nPlaceholder);
      });
      // Update relay labels with current language
      updateRelayLabel(1, door1OpenHigh);
      updateRelayLabel(2, door2OpenHigh);
    }

    let pollingInterval = null;
    let currentPendingCard = 0;
    let door1Name = 'Door 1';
    let door2Name = 'Door 2';
    let door1OpenHigh = false;
    let door2OpenHigh = false;

    // Door settings edit mode
    let doorSettingsEditMode = false;
    let doorSettingsDirty = false;
    let originalDoorSettings = {};

    // Log auto-refresh
    let logAutoRefreshInterval = null;
    let logAutoRefreshEnabled = false;
    let logsLoading = false;

    // Update relay label display
    function updateRelayLabel(door, isHigh) {
      const label = document.getElementById('door' + door + 'RelayLabel');
      label.textContent = isHigh ? t('relayActiveHigh') : t('relayActiveLow');
    }

    // Validate door name input (only allowed characters)
    function validateDoorName(input) {
      input.value = input.value.replace(/[^A-Za-z0-9 _-]/g, '');
    }

    // Edit mode functions
    function enterEditMode() {
      doorSettingsEditMode = true;
      doorSettingsDirty = false;

      // Store original values
      originalDoorSettings = {
        door1Name: document.getElementById('door1Name').value,
        door2Name: document.getElementById('door2Name').value,
        door1Time: document.getElementById('door1Time').value,
        door2Time: document.getElementById('door2Time').value,
        door1OpenHigh: document.getElementById('door1OpenHigh').checked,
        door2OpenHigh: document.getElementById('door2OpenHigh').checked
      };

      // Update UI
      document.getElementById('editDoorBtn').style.display = 'none';
      document.getElementById('saveDoorBtn').style.display = 'inline-flex';
      document.getElementById('cancelDoorBtn').style.display = 'inline-flex';
      document.getElementById('doorControlCard').classList.remove('view-mode');
      document.getElementById('doorControlCard').classList.add('editing');
    }

    function cancelEditMode() {
      if (doorSettingsDirty && !confirm(t('discardChanges'))) return;

      // Restore original values
      document.getElementById('door1Name').value = originalDoorSettings.door1Name;
      document.getElementById('door2Name').value = originalDoorSettings.door2Name;
      document.getElementById('door1Time').value = originalDoorSettings.door1Time;
      document.getElementById('door1TimeVal').textContent = originalDoorSettings.door1Time;
      document.getElementById('door2Time').value = originalDoorSettings.door2Time;
      document.getElementById('door2TimeVal').textContent = originalDoorSettings.door2Time;
      document.getElementById('door1OpenHigh').checked = originalDoorSettings.door1OpenHigh;
      document.getElementById('door2OpenHigh').checked = originalDoorSettings.door2OpenHigh;
      updateRelayLabel(1, originalDoorSettings.door1OpenHigh);
      updateRelayLabel(2, originalDoorSettings.door2OpenHigh);

      exitEditMode();
    }

    function exitEditMode() {
      doorSettingsEditMode = false;
      doorSettingsDirty = false;

      document.getElementById('editDoorBtn').style.display = 'inline-flex';
      document.getElementById('saveDoorBtn').style.display = 'none';
      document.getElementById('cancelDoorBtn').style.display = 'none';
      document.getElementById('doorControlCard').classList.remove('editing');
      document.getElementById('doorControlCard').classList.add('view-mode');
    }

    function markDoorSettingsDirty() {
      if (doorSettingsEditMode) {
        doorSettingsDirty = true;
      }
    }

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
          status.apMode ? t('setupMode') : t('connectedTo') + ' ' + status.ssid;
        document.getElementById('wifiMode').textContent = status.apMode ? t('apMode') : t('station');
        document.getElementById('wifiMode').className = 'badge ' + (status.apMode ? 'warning' : 'success');
        document.getElementById('cardCountDisplay').textContent = status.cardCount;
        document.getElementById('cardCount').textContent = status.cardCount;
        document.getElementById('maxCards').textContent = status.maxCards;
        document.getElementById('ipDisplay').textContent = status.ip;

        // Skip door settings updates if in edit mode
        if (!doorSettingsEditMode) {
          // Door names (update global vars and UI)
          door1Name = status.door1Name || 'Door 1';
          door2Name = status.door2Name || 'Door 2';
          document.getElementById('door1Name').value = door1Name;
          document.getElementById('door2Name').value = door2Name;
          document.getElementById('door1NameDisplay').textContent = door1Name;
          document.getElementById('door2NameDisplay').textContent = door2Name;

          // Door times
          document.getElementById('door1Time').value = status.door1Time;
          document.getElementById('door1TimeVal').textContent = status.door1Time;
          document.getElementById('door2Time').value = status.door2Time;
          document.getElementById('door2TimeVal').textContent = status.door2Time;

          // Door open states (relay type)
          door1OpenHigh = status.door1OpenHigh || false;
          door2OpenHigh = status.door2OpenHigh || false;
          document.getElementById('door1OpenHigh').checked = door1OpenHigh;
          document.getElementById('door2OpenHigh').checked = door2OpenHigh;
          updateRelayLabel(1, door1OpenHigh);
          updateRelayLabel(2, door2OpenHigh);
        } else {
          // Still update display names even in edit mode
          document.getElementById('door1NameDisplay').textContent = door1Name;
          document.getElementById('door2NameDisplay').textContent = door2Name;
        }

        // Update door filter options
        const filterDoor = document.getElementById('filterDoor');
        filterDoor.options[1].textContent = door1Name;
        filterDoor.options[2].textContent = door2Name;

        // Door status (always update - visual indicator only)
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
      badge.textContent = unlocked ? t('unlocked') : t('locked');
      badge.className = 'badge ' + (unlocked ? 'success' : '');
    }

    // Load cards
    async function loadCards() {
      try {
        const cards = await api('/api/cards');
        const container = document.getElementById('cardsTable');

        if (cards.length === 0) {
          container.innerHTML = '<div class="empty-state">' + t('noCardsRegistered') + '</div>';
          return;
        }

        let html = '<table><thead><tr><th>' + t('cardId').replace(':', '') + '</th><th>' + t('name') + '</th><th>' + door1Name + '</th><th>' + door2Name + '</th><th></th></tr></thead><tbody>';
        for (const card of cards) {
          html += '<tr>';
          html += '<td>' + card.id + '</td>';
          html += '<td><input type="text" maxlength="7" value="' + (card.name || '') + '" style="width:80px" oninput="this.value = this.value.replace(/[^A-Za-z0-9 _-]/g, \'\')" onchange="updateCardName(' + card.id + ', this.value, ' + card.door1 + ', ' + card.door2 + ')"></td>';
          html += '<td><input type="checkbox" ' + (card.door1 ? 'checked' : '') + ' onchange="updateCard(' + card.id + ', this.checked, ' + card.door2 + ')"></td>';
          html += '<td><input type="checkbox" ' + (card.door2 ? 'checked' : '') + ' onchange="updateCard(' + card.id + ', ' + card.door1 + ', this.checked)"></td>';
          html += '<td><button class="btn btn-destructive btn-sm" onclick="deleteCard(' + card.id + ')">' + t('delete') + '</button></td>';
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
      markDoorSettingsDirty();
    });
    document.getElementById('door2Time').addEventListener('input', function() {
      document.getElementById('door2TimeVal').textContent = this.value;
      markDoorSettingsDirty();
    });

    // Relay type toggles
    document.getElementById('door1OpenHigh').addEventListener('change', function() {
      updateRelayLabel(1, this.checked);
      markDoorSettingsDirty();
    });
    document.getElementById('door2OpenHigh').addEventListener('change', function() {
      updateRelayLabel(2, this.checked);
      markDoorSettingsDirty();
    });

    // Door name inputs dirty tracking
    document.getElementById('door1Name').addEventListener('input', markDoorSettingsDirty);
    document.getElementById('door2Name').addEventListener('input', markDoorSettingsDirty);

    // Save config
    async function saveConfig() {
      const name1 = document.getElementById('door1Name').value.trim();
      const name2 = document.getElementById('door2Name').value.trim();

      // Validate door names (not empty after sanitization)
      if (name1.length === 0 || name2.length === 0) {
        showToast(t('invalidDoorName'), true);
        return;
      }

      try {
        await api('/api/config', 'POST', {
          door1Time: document.getElementById('door1Time').value,
          door2Time: document.getElementById('door2Time').value,
          door1Name: name1,
          door2Name: name2,
          door1OpenHigh: document.getElementById('door1OpenHigh').checked,
          door2OpenHigh: document.getElementById('door2OpenHigh').checked
        });

        // Update global vars and display
        door1Name = name1;
        door2Name = name2;
        door1OpenHigh = document.getElementById('door1OpenHigh').checked;
        door2OpenHigh = document.getElementById('door2OpenHigh').checked;
        document.getElementById('door1NameDisplay').textContent = door1Name;
        document.getElementById('door2NameDisplay').textContent = door2Name;

        // Exit edit mode on success
        if (doorSettingsEditMode) {
          exitEditMode();
        }

        showToast(t('settingsSaved'));
        loadCards(); // Refresh card table with new door names
      } catch (e) {
        showToast(t('failedToSave'), true);
      }
    }

    // Test door
    async function testDoor(door) {
      try {
        await api('/api/test/door' + door, 'POST');
        showToast(t('door' + door) + ' ' + t('doorUnlocked'));
        setTimeout(loadStatus, 500);
      } catch (e) {
        showToast(t('failedToTestDoor'), true);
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
        showToast(t('failedToStartLearning'), true);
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
          document.getElementById('pendingDoor1Label').textContent = door1Name;
          document.getElementById('pendingDoor2Label').textContent = door2Name;
          showToast(t('cardDetected'));
        } else if (!status.active) {
          // Timeout or cancelled
          stopPolling();
          showToast(t('learningEnded'));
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
        showToast(t('learningCancelled'));
      } catch (e) {
        showToast(t('failedToCancel'), true);
      }
    }

    // Pending card
    async function savePendingCard() {
      try {
        await api('/api/cards', 'POST', {
          id: currentPendingCard,
          name: document.getElementById('pendingName').value,
          door1: document.getElementById('pendingDoor1').checked,
          door2: document.getElementById('pendingDoor2').checked
        });
        document.getElementById('pendingCardSection').style.display = 'none';
        document.getElementById('pendingName').value = '';
        currentPendingCard = 0;
        showToast(t('cardAdded'));
        loadCards();
        loadStatus();
      } catch (e) {
        showToast(t('failedToAddCard'), true);
      }
    }

    function cancelPendingCard() {
      document.getElementById('pendingCardSection').style.display = 'none';
      document.getElementById('pendingName').value = '';
      currentPendingCard = 0;
    }

    // Card management
    async function updateCard(id, door1, door2) {
      try {
        await api('/api/cards', 'POST', { id, door1, door2 });
        showToast(t('cardUpdated'));
      } catch (e) {
        showToast(t('failedToUpdateCard'), true);
        loadCards();
      }
    }

    async function updateCardName(id, name, door1, door2) {
      try {
        await api('/api/cards', 'POST', { id, name, door1, door2 });
        showToast(t('cardUpdated'));
      } catch (e) {
        showToast(t('failedToUpdateCard'), true);
        loadCards();
      }
    }

    async function deleteCard(id) {
      if (!confirm(t('deleteCardConfirm'))) return;
      try {
        await api('/api/cards', 'DELETE', { id });
        showToast(t('cardDeleted'));
        loadCards();
        loadStatus();
      } catch (e) {
        showToast(t('failedToDeleteCard'), true);
      }
    }

    // WiFi
    async function saveWifi() {
      const ssid = document.getElementById('wifiSSID').value;
      const password = document.getElementById('wifiPassword').value;

      if (!ssid) {
        showToast(t('enterNetworkNameError'), true);
        return;
      }

      if (!confirm(t('saveWifiConfirm'))) return;

      try {
        await api('/api/wifi', 'POST', { ssid, password });
        showToast(t('rebooting'));
      } catch (e) {
        showToast(t('failedToSaveWifi'), true);
      }
    }

    // Access Logs
    async function loadLogStats() {
      try {
        const stats = await api('/api/logs/stats');
        document.getElementById('logEntryCount').textContent = stats.entryCount;
        document.getElementById('logFileSize').textContent = (stats.fileSize / 1024).toFixed(1) + ' KB';
        document.getElementById('logCount').innerHTML = stats.entryCount + ' ' + t('entries');
      } catch (e) {
        console.error('Failed to load log stats:', e);
      }
    }

    async function loadLogs() {
      if (logsLoading) return;  // Prevent concurrent requests

      const filterDoor = document.getElementById('filterDoor').value;
      const filterResult = document.getElementById('filterResult').value;
      const limit = document.getElementById('logLimit').value;

      let url = '/api/logs?limit=' + limit;
      if (filterDoor) url += '&door=' + filterDoor;
      if (filterResult) url += '&granted=' + filterResult;

      // Show loading state
      logsLoading = true;
      document.getElementById('logsLoading').style.display = 'flex';
      document.getElementById('refreshLogsBtn').disabled = true;

      try {
        const data = await api(url);
        const container = document.getElementById('logsTable');

        if (data.entries.length === 0) {
          container.innerHTML = '<div class="empty-state">' + t('noLogsYet') + '</div>';
          return;
        }

        let html = '<table><thead><tr>';
        html += '<th>' + t('timestamp') + '</th>';
        html += '<th>' + t('cardId').replace(':', '') + '</th>';
        html += '<th>' + t('name') + '</th>';
        html += '<th>' + t('door1').replace('1', '') + '</th>';
        html += '<th>' + t('result') + '</th>';
        html += '</tr></thead><tbody>';

        for (const entry of data.entries) {
          const rowClass = entry.granted ? 'log-granted' : 'log-denied';
          const doorDisplayName = entry.door === 1 ? door1Name : door2Name;
          html += '<tr class="' + rowClass + '">';
          html += '<td class="log-timestamp">' + entry.timestamp + '</td>';
          html += '<td class="log-card-id">' + entry.cardId + '</td>';
          html += '<td>' + (entry.name || '') + '</td>';
          html += '<td>' + doorDisplayName + '</td>';
          html += '<td><span class="badge ' + (entry.granted ? 'success' : 'destructive') + '">';
          html += entry.granted ? t('granted') : t('denied');
          html += '</span></td>';
          html += '</tr>';
        }

        html += '</tbody></table>';
        container.innerHTML = html;
      } catch (e) {
        console.error('Failed to load logs:', e);
      } finally {
        logsLoading = false;
        document.getElementById('logsLoading').style.display = 'none';
        document.getElementById('refreshLogsBtn').disabled = false;
      }
    }

    // Log auto-refresh functions
    function startLogAutoRefresh() {
      if (logAutoRefreshInterval) return;

      logAutoRefreshEnabled = true;
      loadLogs();  // Immediate first load
      loadLogStats();

      logAutoRefreshInterval = setInterval(function() {
        if (!logsLoading) {
          loadLogs();
          loadLogStats();
        }
      }, 3000);
    }

    function stopLogAutoRefresh() {
      logAutoRefreshEnabled = false;
      if (logAutoRefreshInterval) {
        clearInterval(logAutoRefreshInterval);
        logAutoRefreshInterval = null;
      }
    }

    async function clearLogs() {
      if (!confirm(t('clearLogsConfirm'))) return;

      try {
        await api('/api/logs/clear', 'POST');
        showToast(t('logsCleared'));
        loadLogs();
        loadLogStats();
      } catch (e) {
        showToast(t('failedToClearLogs'), true);
      }
    }

    // Filter change handlers
    document.getElementById('filterDoor').addEventListener('change', loadLogs);
    document.getElementById('filterResult').addEventListener('change', loadLogs);

    // Log limit dropdown handler
    document.getElementById('logLimit').addEventListener('change', loadLogs);

    // Log auto-refresh checkbox handler
    document.getElementById('logAutoRefresh').addEventListener('change', function() {
      if (this.checked) {
        startLogAutoRefresh();
      } else {
        stopLogAutoRefresh();
      }
    });

    // Pause auto-refresh when tab is hidden
    document.addEventListener('visibilitychange', function() {
      if (document.hidden && logAutoRefreshEnabled) {
        clearInterval(logAutoRefreshInterval);
        logAutoRefreshInterval = null;
      } else if (!document.hidden && logAutoRefreshEnabled) {
        logAutoRefreshInterval = setInterval(function() {
          if (!logsLoading) {
            loadLogs();
            loadLogStats();
          }
        }, 3000);
      }
    });

    // Warn about unsaved changes before leaving
    window.addEventListener('beforeunload', function(e) {
      if (doorSettingsEditMode && doorSettingsDirty) {
        e.preventDefault();
        e.returnValue = '';
      }
    });

    // Initial load - set language selector and apply translations
    document.getElementById('langSelect').value = currentLang;
    applyTranslations();
    loadStatus();
    loadCards();
    loadLogStats();
    loadLogs();

    // Refresh status every 5 seconds
    setInterval(loadStatus, 5000);
  </script>
</body>
</html>
)rawliteral";

#endif // WEBUI_H
