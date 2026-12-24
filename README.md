# Adanos FPS

Wymagane są **Adanos Core 0.1.1** z API 1 i Adanos 1.3.1 (1e5bb572) na Windows x64. ReShade instalujesz raz z Core. Pozostałe moduły są opcjonalne.

## Instalacja i obsługa

Przy zamkniętej grze rozpakuj wydanie ZIP obok `adanos.exe`. Sprawdź obecność `AdanosPlugins\AdanosFPS.dll`. Ustawienia otworzysz klawiszem **F6**. Zmiany trafiają do `AdanosFPS.ini` obok pliku gry. Wzór `.ini.example` można zostawić bez zmian.

Licznik w lewym górnym rogu pokazuje liczbę zdarzeń prezentacji klatki na sekundę. Próbki są pobierane co około pół sekundy. F6 pozwala ukryć licznik. Przy zainstalowanym i aktywnym TimeMultiplier pojawia się także bieżący mnożnik. Generowanie klatek może wpływać na różnicę między wynikiem a obrazem monitora.

## Odczyty sprzętowe od 0.1.1

W F6 → FPS można niezależnie włączyć każdy odczyt, także przy ukrytym FPS. Domyślnie wszystkie cztery są wyłączone. Pasek pokazuje wartości dla całego systemu, z uwzględnieniem innych aplikacji. Odświeża je w tle co około sekundę.

| Opcja w sekcji `[Metrics]` w AdanosFPS.ini | Znaczenie |
|---|---|
| ShowRAM | Zajęta i całkowita pamięć fizyczna w GiB |
| ShowVRAM | Zajęta pamięć dedykowana wszystkich kart w GiB. Bez pamięci współdzielonej |
| ShowCPU | Średnie obciążenie procesorów logicznych w % |
| ShowGPU | Obciążenie najbardziej zajętego silnika spośród wszystkich GPU w % |

Wartość 1 włącza wybraną opcję, 0 ją wyłącza. Symbol „—” oznacza oczekiwanie na próbkę lub brak odczytu. Sterownik i Windows muszą udostępniać odpowiednie liczniki. Na komputerze z kilkoma kartami najbardziej obciążonym układem może być inna karta niż używana przez grę. Wtyczka korzysta z [systemowych liczników Windows](https://learn.microsoft.com/en-us/windows/win32/api/pdh/nf-pdh-pdhaddenglishcounterw) i [zasady najbardziej obciążonego silnika](https://devblogs.microsoft.com/directx/gpus-in-the-task-manager/). Różnice względem Menedżera zadań mogą wynikać z czasu próbkowania i sposobu liczenia.

Aby wyłączyć wtyczkę, po zamknięciu gry dodaj końcówkę `.off` do nazwy DLL. W razie problemów sprawdź wpis AdanosFPS w `AdanosPlugins.log`.

## Budowanie

Pobierz SDK z wydania Core 0.1.1 albo umieść repozytorium Adanos-Core obok tego projektu. W PowerShell uruchom `.\build.ps1` lub `.\release.ps1`. Jeżeli używasz rozpakowanego SDK, dodaj `-Sdk 'ścieżka\sdk'`. Wymagany jest MSVC 2022 x64 z Windows SDK. Paczka trafia do `dist`.
