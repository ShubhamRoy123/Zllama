# Install Ldrago on Windows

Build Release first:

```powershell
cmake --build build --config Release
```

Create a normal `setup.exe`-style installer:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\make_setup.ps1
```

The setup file is created here:

```text
dist\LdragoSetup.exe
```

Share `dist\LdragoSetup.exe` with users. It contains runtime files only, not the `src` folder. By default it bundles one runnable `.gguf` model, preferring `models\phi31.gguf`.

To bundle every `.gguf` model instead:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\make_setup.ps1 -AllModels
```

After installing, users can open a new terminal and run:

```powershell
Ldrago
```

For the GUI:

```powershell
LdragoGUI
```

Setup also creates a Desktop shortcut named `Ldrago` for the GUI.

Install for the current Windows user:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\install.ps1
```

After install, open a new terminal and run:

```powershell
Ldrago
```

This starts the terminal/local-agent mode. To open the windowed GUI, run:

```powershell
LdragoGUI
```

The installer copies `LdragoGUI.exe`, `my_agent.exe`, required DLLs, and the `models` folder to:

```text
%LOCALAPPDATA%\Programs\Ldrago
```

If you do not want to copy local models during install:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\install.ps1 -SkipModels
```

Uninstall:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\uninstall.ps1
```
