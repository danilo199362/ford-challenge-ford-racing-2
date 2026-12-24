# Ford Racing 2 – Ford Challenge 0.8.32

**[Download v0.8.32](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.32)** · [Release notes](RELEASE_NOTES.md) · [Source code](Sorgenti) · [Guida italiana](LEGGIMI.txt)

Install the packages in this order, with Ford Racing 2 (PC 2004) closed.

[Public Patch 25.97](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v25.97) → [Expansion 3.1.95](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.1.95) → [Ford Challenge 0.8.32](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.32)

The public patch works on its own. Ford Challenge requires both the patch and the expansion. Choose the installer under **Assets** to play. The full ZIP includes the sources. Run `.\Compila.ps1` from the extracted folder in PowerShell with Visual Studio C++ x86 build tools and the .NET Framework C# compiler installed.

## Prima release pubblica

La mod propone 73 sfide su 30 piste in 12 modalità, inclusa Drift. I progressi sono separati per pilota. Vincendo tutte le sfide a Difficile si sblocca Super difficile.

### Installazione

1. A gioco chiuso installa la patch pubblica 25.97 e poi l'espansione 3.1.95.
2. Avvia l'installer di Ford Challenge 0.8.32 e seleziona la cartella che contiene `fr2.exe`.
3. Premi **Install / Update**. Se richiesto, indica la cartella di Ford Racing 3 che contiene `fr3.exe` per importare le immagini dei premi.
4. Avvia il gioco, seleziona il profilo e apri Ford Challenge. Chi aggiorna dalla 0.8.31 può continuare la carriera esistente.

Per rimuovere la mod, chiudi il gioco e seleziona **Uninstall** dallo stesso installer. La patch, l'espansione e i progressi restano disponibili.

### Sorgenti e compilazione

Il [catalogo delle sfide](Sorgenti/sfide.tsv), i [test](Sorgenti/Test.c) e il [codice delle traduzioni](Sorgenti/Lingue.h) sono nella cartella `Sorgenti`. Su Windows servono Visual Studio Build Tools con C++ x86 e il compilatore C# di .NET Framework. Esegui `.\Compila.ps1` dalla cartella estratta.

## Languages

The new in-game text follows the language selected in Ford Racing 2. English (UK and US), German, French, Italian, Spanish, Portuguese, Czech, Polish and Russian are supported. Czech, Polish and Russian require the corresponding original language and font files. Voice recordings are unchanged.
