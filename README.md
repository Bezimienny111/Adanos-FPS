# Adanos FPS

Wymagane są **Adanos Core 0.1.0** z API 1 i Adanos 1.3.1 (1e5bb572) na Windows x64. ReShade instalujesz raz z Core. Pozostałe moduły są opcjonalne.

## Instalacja i obsługa

Przy zamkniętej grze rozpakuj wydanie ZIP obok `adanos.exe`. Sprawdź obecność `AdanosPlugins\AdanosFPS.dll`. Ustawienia otworzysz klawiszem **F6**. Zmiany trafiają do `AdanosFPS.ini` obok pliku gry. Wzór `.ini.example` można zostawić bez zmian.

Licznik w lewym górnym rogu pokazuje liczbę zdarzeń prezentacji klatki na sekundę. Próbki są pobierane co około pół sekundy. F6 pozwala ukryć licznik. Przy zainstalowanym i aktywnym TimeMultiplier pojawia się także bieżący mnożnik. Generowanie klatek może wpływać na różnicę między wynikiem a obrazem monitora.

Aby wyłączyć wtyczkę, po zamknięciu gry dodaj końcówkę `.off` do nazwy DLL. W razie problemów sprawdź wpis AdanosFPS w `AdanosPlugins.log`.

## Budowanie

Pobierz SDK z wydania Core 0.1.0 albo umieść repozytorium Adanos-Core obok tego projektu. W PowerShell uruchom `.\build.ps1` lub `.\release.ps1`. Jeżeli używasz rozpakowanego SDK, dodaj `-Sdk 'ścieżka\sdk'`. Wymagany jest MSVC 2022 x64 z Windows SDK. Paczka trafia do `dist`.
