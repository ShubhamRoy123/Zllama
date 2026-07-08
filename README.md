# Ldrago

Ldrago is a Windows-first local/online AI assistant with a terminal agent, a GUI, local GGUF model support through `llama.cpp`, online API support, and helper scripts for installing or packaging the app.

The repository does not include `models/` or `build-setup/`. Keep local GGUF models and generated build folders outside Git.

## Features

- Terminal agent executable: `my_agent.exe`
- Windowed GUI executable: `LdragoGUI.exe`
- Local GGUF model backend powered by `llama.cpp`
- Online API backend for OpenAI-compatible and Gemini-style providers
- Optional HTTP server mode for the web UI in `src/index.html`
- Windows install and uninstall scripts
- Windows setup package generation with IExpress

## Requirements

- Windows 10 or later
- Git
- CMake 3.18 or later
- Visual Studio 2022 Build Tools or Visual Studio with the Desktop development with C++ workload
- A local `.gguf` model file for local mode, or an API key for online mode

Optional:

- PowerShell 5 or later for install and packaging scripts
- VS Code for development

## Get The Source

```powershell
git clone https://github.com/ShubhamRoy123/Zllama.git
cd Zllama
```

If `external/llama-latest` is missing in your checkout, initialize submodules or place the required `llama.cpp` source there before configuring CMake.

```powershell
git submodule update --init --recursive
```

## Models

Local model files are intentionally not committed. Create a local `models` folder and put your GGUF model there:

```powershell
New-Item -ItemType Directory -Force models
```

Recommended names used by the install scripts:

```text
models\phi31.gguf
models\phi3.gguf
```

You can also pass any model path directly when running:

```powershell
.\build\Release\my_agent.exe --model "D:\path\to\model.gguf"
```

## Build

Configure the project:

```powershell
cmake -S . -B build
```

Build the Release binaries:

```powershell
cmake --build build --config Release
```

Expected Release outputs:

```text
build\Release\my_agent.exe
build\Release\LdragoGUI.exe
build\Release\ggml.dll
build\Release\ggml-base.dll
build\Release\ggml-cpu.dll
build\Release\llama.dll
```

## Run

Run with a local model:

```powershell
.\build\Release\my_agent.exe --model ".\models\phi31.gguf"
```

Run the GUI:

```powershell
.\build\Release\LdragoGUI.exe
```

Run in chat-only mode:

```powershell
.\build\Release\my_agent.exe --model ".\models\phi31.gguf" --chat-only
```

Run with agent actions enabled:

```powershell
.\build\Release\my_agent.exe --model ".\models\phi31.gguf" --agent
```

Run the local HTTP server:

```powershell
.\build\Release\my_agent.exe --model ".\models\phi31.gguf" --server --port 9090
```

Then open:

```text
http://localhost:9090
```

## Online API Mode

Use online mode when you want the agent to call a hosted model instead of a local GGUF model.

Set an API key in the environment:

```powershell
$env:LDRAGO_API_KEY="your_api_key_here"
```

Optional API settings:

```powershell
$env:LDRAGO_API_MODEL="gpt-4o-mini"
$env:LDRAGO_API_URL="https://api.openai.com/v1/chat/completions"
```

Run online mode:

```powershell
.\build\Release\my_agent.exe --online
```

Run online server mode:

```powershell
.\build\Release\my_agent.exe --online --server --port 9090
```

The GUI can also save provider settings to `.ldrago_api_config.txt`.

## Install For Current User

Build Release first:

```powershell
cmake --build build --config Release
```

Install:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\install.ps1
```

The installer copies binaries and runtime DLLs to:

```text
%LOCALAPPDATA%\Programs\Ldrago
```

It also adds that folder to the user `PATH` and creates a desktop shortcut.

Open a new terminal and run:

```powershell
Ldrago
```

Open the GUI:

```powershell
LdragoGUI
```

Install without copying local models:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\install.ps1 -SkipModels
```

Uninstall:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\uninstall.ps1
```

## Build A Setup Installer

Build Release first:

```powershell
cmake --build build --config Release
```

Create `dist\LdragoSetup.exe`:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\make_setup.ps1
```

Create an installer without models:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\make_setup.ps1 -SkipModels
```

Bundle every local `.gguf` model:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\make_setup.ps1 -AllModels
```

## Useful Options

```text
--model PATH              Use a local GGUF model
-m PATH                   Same as --model
--diffusion-model PATH    Use a local diffusion model path
--online, --api           Use the online API backend
--local                   Use the local backend
--server                  Start HTTP server mode
--port PORT               Server port, default 9090
--chat-only               Disable agent file/action tools
--agent                   Enable agent file/action tools
--model-type TYPE         Set local model type
```

Useful environment variables:

```text
LDRAGO_LOCAL_MODEL
LDRAGO_DIFFUSION_MODEL
LDRAGO_LOCAL_MODEL_TYPE
LDRAGO_API_KEY
OPENAI_API_KEY
LDRAGO_API_URL
LDRAGO_API_MODEL
LDRAGO_API_DIFFUSION_MODEL
```

## Repository Hygiene

Do not commit local models or generated build output. These paths are ignored:

```text
models/
build/
build-setup/
```

If a generated file is accidentally tracked, remove it from Git without deleting the local file:

```powershell
git rm --cached -r models build-setup
```

## Troubleshooting

If CMake cannot find a compiler, install Visual Studio Build Tools and open a new Developer PowerShell.

If the app cannot find a local model, pass `--model "D:\path\to\model.gguf"` or place a `.gguf` file in `models\`.

If installed commands are not found, open a new terminal so the updated user `PATH` is loaded.

If required DLLs are missing during install, rebuild Release and confirm the files exist in `build\Release`.

## License

This project is licensed under the GNU General Public License v3.0. See [License](License).
