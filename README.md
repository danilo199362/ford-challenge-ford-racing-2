# Ford Racing 2 - Ford Challenge v0.8.40

[Download v0.8.40](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.40) · [Release notes](RELEASE_NOTES.md) · [Source code](Sorgenti) · [Guida italiana](LEGGIMI.txt)

[Public Patch 26.02](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v26.02) → [Expansion 3.1.98](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.1.98) → [Ford Challenge 0.8.40](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.40)

Close Ford Racing 2 (PC 2004). Install the public patch and expansion first, then run the Ford Challenge installer in the same folder and select **Install / Update**. If prompted, select your local Ford Racing 3 folder containing `fr3.exe` to import reward images. Use Expansion 3.1.98 for the updated Drift limits.

## Novità

La carriera comprende 73 sfide su 30 piste in 12 modalità. Inseguimento passa a quattro avversari e Duello a tre in tre giri. La mod segnala gli sblocchi a difficoltà superiori, gli scudetti, le coppe Competizione e il trofeo Ford Challenge. Corregge anche la visualizzazione delle coppe Gara standard e Sfida a tempo. Puoi proseguire con il tuo pilota. Per gli avvisi contano i nuovi sblocchi.

A gioco chiuso installa i pacchetti nella stessa cartella di Ford Racing 2 PC 2004. La patch pubblica funziona anche da sola. Per Ford Challenge installa prima la patch e l’espansione. Se richiesto, indica la cartella di Ford Racing 3 che contiene `fr3.exe`.

## Build

Run `.\Compila.ps1` in PowerShell with Visual Studio C++ x86 build tools and the .NET Framework C# compiler. The script runs the career tests and builds the installer.

## Changes since 0.8.32

- **Drafting** now uses four opponents. **Duel** uses three opponents over three laps. Several event assignments have changed, including the Focus Rally Car at Logging Company and the RS200 at Oil Refinery.
- FC69 on White Sands reverse uses the off-road Drift rules from Expansion 3.1.98. The Escort RS2000 has 2:30 to score 5,000 on Easy, 7,500 on Medium or 9,900 on Hard and cross the finish line.
- The vehicle reward screen returns when you unlock a higher difficulty for a car. New awards get individual notifications for the seven series badges, fourteen competition cups and the Ford Challenge trophy.
- The Ford Collection cabinet and summary now check directional wins for Standard Race and Time Attack. This prevents a single legacy flag from showing an unearned cup. Completed imported progress is retained.
- Existing careers can continue. Award notifications appear for new unlocks. Back up your profile before updating if you plan to return to an earlier version.
