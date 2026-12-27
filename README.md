# Adanos FPS 0.1.3

[Polski](#polski) · [English](#english)

## Polski

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

[**🐞 Zgłoś błąd na Discordzie**](https://discord.gg/hP2g4MQS5T) · Podaj nazwę wtyczki i numery wersji gry, Core oraz wtyczki. Opisz, jak odtworzyć problem.

W **F6** kliknij **Auto**, **PL** lub **EN** w nagłówku dowolnej zakładki. Core 0.1.21 od razu zmieni język wtyczek i zapisze wybór w `AdanosCore.ini`. Tryb Auto korzysta z języka tekstów gry.

Wymagane są **Adanos Core 0.1.1** z API 1 i Adanos 1.3.1 (1e5bb572) na Windows x64. ReShade instalujesz raz z Core. Pozostałe moduły są opcjonalne.

## Instalacja i obsługa

Przy zamkniętej grze rozpakuj wydanie ZIP obok `adanos.exe`. Sprawdź obecność `AdanosPlugins\AdanosFPS.dll`. Ustawienia otworzysz klawiszem **F6**. Zmiany trafiają do `AdanosFPS.ini` obok pliku gry. Wzór `.ini.example` można zostawić bez zmian.

Licznik w lewym górnym rogu pokazuje liczbę zdarzeń prezentacji klatki na sekundę. Próbki są pobierane co około pół sekundy. F6 pozwala ukryć licznik. Przy zainstalowanym i aktywnym TimeMultiplier pojawia się także bieżący mnożnik. Generowanie klatek może wpływać na różnicę między wynikiem a obrazem monitora.

## Nagrywanie od 0.1.2

Z Core 0.1.10 licznik, mnożnik i statystyki trafiają do wspólnej warstwy HUD renderowanej w klatce Direct3D 12. W starszym Core lub w trybie awaryjnym FPS nadal używa okna Windows. W takim trybie samo przechwytywanie gry przez OBS może pominąć licznik.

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

Pobierz SDK z wydania Core 0.1.21 albo umieść repozytorium Adanos-Core obok tego projektu. W PowerShell uruchom `.\build.ps1` lub `.\release.ps1`. Jeżeli używasz rozpakowanego SDK, dodaj `-Sdk 'ścieżka\sdk'`. Wymagany jest MSVC 2022 x64 z Windows SDK. Paczka trafia do `dist`.

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

## English

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

[**🐞 Report a bug on Discord**](https://discord.gg/hP2g4MQS5T) · Include your Adanos and Core versions, the plugin name and version, and steps to reproduce the issue.

Close the game. Install [Adanos Core 0.1.23](https://github.com/Bezimienny111/Adanos-Core) with compatible ReShade on Adanos 1.3.1 (1e5bb572), Windows x64. Keep any existing ReShade files. Place `AdanosPlugins/AdanosFPS.dll` in the folder containing `adanos.exe` and start the game normally. F6 saves changes to `AdanosFPS.ini` beside the executable.

In **F6**, click **Auto**, **PL** or **EN** at the top of any tab. Core switches the plugin language immediately and saves your choice in `AdanosCore.ini`. Auto follows the game text language.

Open **F6 → FPS** to toggle the frame counter, RAM, dedicated GPU memory, CPU usage and GPU usage independently. Only the frame counter is enabled by default. With TimeMultiplier installed, the display also shows the current speed boost.

The frame counter measures presentation events over roughly half a second. Frame generation may affect the result. Resource readings cover the whole system and refresh about once a second. A dash means the sample is pending or unavailable. On multi-GPU systems the busiest GPU may differ from the one running the game. Game-only capture may omit the counter when the Windows overlay fallback is active.

To disable the plugin, close the game and append `.off` to the DLL name. For a source build, place the Adanos-Core repository beside this project and run `.\build.ps1` with Visual Studio 2022 x64 C++ tools and the Windows SDK installed.

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

## Licencja / License

Własny kod projektu udostępniamy na [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-FPS/blob/main/LICENSE). [Kod źródłowy](https://github.com/Bezimienny111/Adanos-FPS) jest dostępny na GitHubie. Wybierz tag zgodny z numerem wydania.

Original project code is licensed under the [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-FPS/blob/main/LICENSE). Get the [source code](https://github.com/Bezimienny111/Adanos-FPS) from the tag matching your release.
