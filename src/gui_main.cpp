/* ================================================================================
STANDARD PROPRIETARY END-USER LICENSE AGREEMENT (EULA)
================================================================================
LICENSE TYPE: CLOSED SOURCE - PROPRIETARY - NON-DISTRIBUTABLE
COPYRIGHT HOLDER: SHUBHAM ROY 
EFFECTIVE YEAR: 2026 ALL RIGHTS RESERVED

IMPORTANT-READ CAREFULLY: This End-User License Agreement ("EULA") is a legal 
agreement between you (either an individual or a single entity) and the Copyright 
Holder, SHUBHAM ROY, for the software product accompanying this EULA, which includes 
computer software, source code, binaries, object code, associated media, printed 
materials, and "online" or electronic documentation ("Software").

BY INITIALIZING, DOWNLOADING, COPYING, INSTALLING, OR OTHERWISE USING THE SOFTWARE, 
YOU AGREE TO BE BOUND BY THE TERMS OF THIS EULA. IF YOU DO NOT AGREE TO THE TERMS 
OF THIS EULA, DO NOT DOWNLOAD, INSTALL, COPY, OR USE THE SOFTWARE.

--------------------------------------------------------------------------------
1. INTELLECTUAL PROPERTY OWNERSHIP AND COPYRIGHT ASSERTION
--------------------------------------------------------------------------------
1.1 Ownership. The Software is protected by national copyright laws, international 
copyright treaties, and other intellectual property laws and treaties. The Software 
is licensed, not sold. All title, ownership rights, and intellectual property 
rights in and to the Software (including but not limited to any source code, 
algorithms, architecture, visual interfaces, graphics, animations, video, audio, 
music, text, and applets incorporated into the Software) are exclusively owned 
by the creator, SHUBHAM ROY.

1.2 Reservation of Rights. All rights not expressly granted to you under this EULA 
are strictly reserved by SHUBHAM ROY. No implied licenses are granted under any 
intellectual property rights.

--------------------------------------------------------------------------------
2. RESTRICTIONS ON USE, MODIFICATION, AND DISTRIBUTION
--------------------------------------------------------------------------------
2.1 No Copying or Duplication. You may not copy, duplicate, replicate, or 
reproduce the Software, source code, or documentation, in whole or in part, via 
any medium, electronic, mechanical, or otherwise, without the prior express 
written consensus of SHUBHAM ROY.

2.2 No Modification or Derivative Works. You shall not modify, adapt, alter, 
translate, or create derivative works based upon the Software or any portion of 
its source code. You shall not merge the Software into any other computer program 
or code structure.

2.3 Reverse Engineering Prohibited. You strictly agree not to decompile, 
disassemble, decrypt, extract, or reverse-engineer the source code, core algorithms, 
or underlying architecture of the Software, nor attempt to bypass any technological 
measures implemented to protect the code base.

2.4 No Distribution or Sublicensing. You are strictly prohibited from distributing, 
conveying, publishing, renting, leasing, lending, selling, sublicensing, assigning, 
or transferring the Software or your rights under this EULA to any third party under 
any circumstances. Any such unauthorized transfer shall be deemed null and void 
and constitutes an immediate material breach.

--------------------------------------------------------------------------------
3. CONFIDENTIALITY AND TRADE SECRETS
--------------------------------------------------------------------------------
3.1 Confidential Information. You acknowledge that the Software, including its 
source code structure, organization, layout, and logic, constitutes highly valuable 
confidential trade secrets belonging exclusively to SHUBHAM ROY. 

3.2 Non-Disclosure. You agree to maintain the absolute confidentiality of the 
source code and shall not disclose, expose, or demonstrate the code structure 
to any third party without explicit prior written authorization.

--------------------------------------------------------------------------------
4. TERMINATION OF AGREEMENT
--------------------------------------------------------------------------------
4.1 Automatic Termination. Without prejudice to any other rights, SHUBHAM ROY 
may terminate this EULA immediately and automatically if you fail to comply with 
any terms and conditions stated herein. 

4.2 Effect of Termination. Upon termination, you must immediately cease all use 
of the Software and permanently destroy all copies, binaries, and source files 
of the Software in your possession, custody, or control.

--------------------------------------------------------------------------------
5. ENFORCEMENT AND REMEDIES FOR INFRINGEMENT
--------------------------------------------------------------------------------
5.1 Legal Remedies. Any unauthorized copying, distribution, modification, or 
exposure of this source code will be prosecuted to the maximum extent permitted 
by law. SHUBHAM ROY reserves the right to seek emergency injunctive relief, 
statutory damages, legal fees, and civil or criminal penalties against any 
individual or entity found in violation of this copyright.

5.2 Jurisdiction. This Agreement shall be governed by, construed, and enforced 
in accordance with the substantive laws of India, including the Indian Copyright 
Act, 1957 (Sections 51, 63, and associated provisions), without regard to its 
conflict of laws principles.

--------------------------------------------------------------------------------
6. DISCLAIMER OF WARRANTY AND LIMITATION OF LIABILITY
--------------------------------------------------------------------------------
6.1 NO WARRANTY. THE SOFTWARE IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND, 
EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES 
OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. THE ENTIRE RISK AS TO 
THE QUALITY AND PERFORMANCE OF THE SOFTWARE IS WITH YOU.

6.2 LIMITATION OF LIABILITY. IN NO EVENT SHALL THE COPYRIGHT HOLDER, SHUBHAM ROY, 
BE LIABLE FOR ANY CONSEQUENTIAL, INCIDENTAL, DIRECT, INDIRECT, SPECIAL, PUNITIVE, 
OR OTHER DAMAGES WHATSOEVER (INCLUDING, WITHOUT LIMITATION, DAMAGES FOR LOSS OF 
BUSINESS PROFITS, BUSINESS INTERRUPTION, LOSS OF BUSINESS INFORMATION, OR OTHER 
PECUNIARY LOSS) ARISING OUT OF THIS AGREEMENT OR THE USE OF OR INABILITY TO USE 
THE SOFTWARE.
================================================================================ */


#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <richedit.h>
#include <dwmapi.h>
#include <urlmon.h>
#include <shellapi.h>
#include <string>
#include <thread>
#include <mutex>
#include <vector>
#include <sstream>
#include <filesystem>
#include <fstream>
#include <regex>
#include <cctype>
#include "resource.h"
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "urlmon.lib")

// ── Fallback RichEdit macros ──────────────────────────────────────────────────
#ifndef CFM_COLOR
#  define CFM_COLOR          0x40000000L
#endif
#ifndef SCF_SELECTION
#  define SCF_SELECTION      0x0001
#endif
#ifndef EM_SETCHARFORMAT
#  define EM_SETCHARFORMAT   (WM_USER+68)
#endif
#ifndef EM_SETBKGNDCOLOR
#  define EM_SETBKGNDCOLOR   (WM_USER+67)
#endif
#ifndef EM_GETTEXTLENGTHEX
#  define EM_GETTEXTLENGTHEX (WM_USER+95)
#endif
#ifndef GTL_DEFAULT
#  define GTL_DEFAULT        0
#endif

// ── Palette (dark theme, swapped in light theme) ──────────────────────────────
static COLORREF CB_MAIN   = RGB(0x0D,0x0F,0x17);
static COLORREF CB_SIDE   = RGB(0x09,0x0B,0x12);
static COLORREF CB_SURF   = RGB(0x16,0x18,0x22);
static COLORREF CB_INPUT  = RGB(0x1A,0x1D,0x2A);
static COLORREF CB_CODE   = RGB(0x10,0x12,0x1B);
static COLORREF CB_HOVER  = RGB(0x1E,0x22,0x32);
static COLORREF CB_BORDER = RGB(0x2A,0x2E,0x42);
static COLORREF CB_BORDERL= RGB(0x38,0x3D,0x56);
static COLORREF CT_MAIN   = RGB(0xE3,0xE4,0xF0);
static COLORREF CT_DIM    = RGB(0x8A,0x8D,0xA8);
static COLORREF CT_DIMMER = RGB(0x50,0x54,0x6E);
static COLORREF CA_BLUE   = RGB(0x4A,0x7F,0xFF);
static COLORREF CA_PURP   = RGB(0xC0,0x84,0xFF);
static COLORREF CA_GREEN  = RGB(0x34,0xD3,0x99);
static COLORREF CA_RED    = RGB(0xF8,0x71,0x71);
static COLORREF CA_YELL   = RGB(0xFB,0xBF,0x24);
static COLORREF CK_KW     = RGB(0x79,0xB8,0xFF);
static COLORREF CK_STR    = RGB(0x9E,0xCB,0xFF);
static COLORREF CK_CMT    = RGB(0x55,0x5E,0x78);
static COLORREF CK_FN     = RGB(0xB3,0x92,0xF0);

static void SetLightPalette() {
    CB_MAIN   = RGB(0xF8,0xF9,0xFD);
    CB_SIDE   = RGB(0xEE,0xF2,0xF9);
    CB_SURF   = RGB(0xFF,0xFF,0xFF);
    CB_INPUT  = RGB(0xFF,0xFF,0xFF);
    CB_CODE   = RGB(0xF3,0xF5,0xFA);
    CB_HOVER  = RGB(0xE2,0xE8,0xF6);
    CB_BORDER = RGB(0xD0,0xD5,0xE2);
    CB_BORDERL= RGB(0xB8,0xBF,0xD4);
    CT_MAIN   = RGB(0x18,0x1E,0x36);
    CT_DIM    = RGB(0x6B,0x72,0x8A);
    CT_DIMMER = RGB(0x9C,0xA3,0xB8);
    CA_BLUE   = RGB(0x26,0x63,0xEB);
    CA_PURP   = RGB(0x7C,0x3A,0xED);
    CA_GREEN  = RGB(0x10,0xB9,0x81);
    CA_RED    = RGB(0xDC,0x26,0x26);
    CA_YELL   = RGB(0xD9,0x77,0x06);
    CK_KW     = RGB(0x1A,0x6E,0xE8);
    CK_STR    = RGB(0x00,0x7A,0x72);
    CK_CMT    = RGB(0x6B,0x78,0x9A);
    CK_FN     = RGB(0x7C,0x3A,0xED);
}
static void SetDarkPalette() {
    CB_MAIN   = RGB(0x0D,0x0F,0x17);
    CB_SIDE   = RGB(0x09,0x0B,0x12);
    CB_SURF   = RGB(0x16,0x18,0x22);
    CB_INPUT  = RGB(0x1A,0x1D,0x2A);
    CB_CODE   = RGB(0x10,0x12,0x1B);
    CB_HOVER  = RGB(0x1E,0x22,0x32);
    CB_BORDER = RGB(0x2A,0x2E,0x42);
    CB_BORDERL= RGB(0x38,0x3D,0x56);
    CT_MAIN   = RGB(0xE3,0xE4,0xF0);
    CT_DIM    = RGB(0x8A,0x8D,0xA8);
    CT_DIMMER = RGB(0x50,0x54,0x6E);
    CA_BLUE   = RGB(0x4A,0x7F,0xFF);
    CA_PURP   = RGB(0xC0,0x84,0xFF);
    CA_GREEN  = RGB(0x34,0xD3,0x99);
    CA_RED    = RGB(0xF8,0x71,0x71);
    CA_YELL   = RGB(0xFB,0xBF,0x24);
    CK_KW     = RGB(0x79,0xB8,0xFF);
    CK_STR    = RGB(0x9E,0xCB,0xFF);
    CK_CMT    = RGB(0x55,0x5E,0x78);
    CK_FN     = RGB(0xB3,0x92,0xF0);
}

// ── Layout constants ──────────────────────────────────────────────────────────
static const int SB_W    = 200;
static const int TB_H    = 46;
static const int IB_H    = 72;
static const int CP_DEFAULT_W = 310;
static const int CP_MIN_W = 220;
static const int CHAT_MIN_W = 360;
static const int SPLIT_W = 8;
static const int INSET   = 14;
static const int SIDE_LIST_Y = 262;
static const int SIDE_CHAT_H = 34;
static const int SIDE_FILE_H = 24;
static const int CODE_HEAD_H = 96;
static const int CODE_SAVE_W = 72;

// ── Control IDs ───────────────────────────────────────────────────────────────
enum {
    ID_CHAT=101, ID_CODE=102, ID_INPUT=103, ID_SEND=104,
    ID_NEW=201, ID_MODE=202, ID_THEME=203, ID_CODEPAN=204, ID_DELETE=205, ID_BACKEND=206,
    ID_SAVEFILE=207, ID_SERVER=208,
    WM_GOT_LINE = WM_APP+1,
    TID_TYPE    = 1
};

// ── Globals ───────────────────────────────────────────────────────────────────
static HWND  g_wnd=0, g_chat=0, g_code=0, g_inp=0, g_send=0;
static HWND  g_bSaveFile=0;
static HWND  g_bNew=0, g_bMode=0, g_bTheme=0, g_bCode=0, g_bDelete=0, g_bBackend=0, g_bServer=0;
static HFONT g_fUI=0, g_fChat=0, g_fMono=0, g_fTitle=0, g_fSemi=0;
static HBRUSH g_brMain=0, g_brSide=0, g_brInput=0, g_brCode=0;
static HICON g_hLogo=0;

static HANDLE g_hin=0, g_hout=0;
static PROCESS_INFORMATION g_pi={};
static PROCESS_INFORMATION g_serverPi={};
static std::mutex g_mtx;
static std::vector<std::string> g_q;

// ── FIX-B: Partial-line accumulator ──────────────────────────────────────────
// ReadFile returns up to 512 bytes at a time with no guarantee of line breaks.
// We accumulate into g_lineBuf and only push complete lines (ending with \n).
static std::string g_lineBuf;

// ── FIX-A: Pending filename from [[FILE:name]] tag ────────────────────────────
static std::string g_pendingFileName;

static std::string g_twTarget;
static size_t      g_twPos=0;
static bool        g_twActive=false;
static bool        g_twLabelPrinted=false;

static bool g_codeOpen  = false;
static bool g_draggingCodeSplit = false;
static int  g_codePanelW = CP_DEFAULT_W;
static bool g_lightMode = false;
static bool g_agentMode = true;
static bool g_onlineMode = false;
static bool g_serverRunning = false;
static const int SERVER_PORT = 9090;
static std::string g_apiProvider = "chatgpt";
static std::string g_apiKey;
static std::string g_apiModel = "gpt-4o-mini";
static std::string g_apiUrl = "https://api.openai.com/v1/chat/completions";
static std::string g_localModelPath = "models/phi31.gguf";
static int  g_selChat   = -1;
static int  g_selFile   = -1;
static bool g_inCodeBlock = false;
static std::string g_activeCodeBlock;
static std::vector<std::string> g_chatList;

static std::vector<std::string> g_chatCodeContents = std::vector<std::string>(g_chatList.size());
static std::vector<std::string> g_chatTranscripts = std::vector<std::string>(g_chatList.size());

struct ChatFileEntry {
    std::string label;
    std::filesystem::path path;
    std::string preview;
};

static std::vector<bool> g_chatExpanded = std::vector<bool>(g_chatList.size(), true);
static std::vector<std::vector<ChatFileEntry>> g_chatFiles = std::vector<std::vector<ChatFileEntry>>(g_chatList.size());
static bool g_loadingMemory = false;
static bool g_renderingMemory = false;

namespace fs = std::filesystem;

static const char* MEMORY_FILE = ".ldrago_recent_memory.txt";
static const char* API_CONFIG_FILE = ".ldrago_api_config.txt";
static void SaveMemory();
static void RenderChatTranscript(int chatIdx);
static void LoadCodePreview(int chatIdx, int fileIdx = -1);
static bool ShowApiSettingsDialog(HWND parent);

static fs::path AppDir() {
    char path[MAX_PATH]{};
    DWORD n = GetModuleFileNameA(NULL, path, MAX_PATH);
    if(n == 0 || n >= MAX_PATH) return fs::current_path();
    return fs::path(path).parent_path();
}

static int BoundCodePanelWidth(int windowW, int desiredW) {
    int maxW = windowW - SB_W - INSET * 2 - CHAT_MIN_W;
    if(maxW < CP_MIN_W) maxW = CP_MIN_W;
    if(desiredW < CP_MIN_W) return CP_MIN_W;
    if(desiredW > maxW) return maxW;
    return desiredW;
}

static int CodePanelWidthForWindow(int windowW) {
    return BoundCodePanelWidth(windowW, g_codePanelW);
}

static RECT CodeSplitterRect(int W, int H) {
    int cW = CodePanelWidthForWindow(W);
    int cx = W - cW;
    return RECT{cx - SPLIT_W / 2, TB_H, cx + SPLIT_W / 2, H};
}

static fs::path DetectWorkspaceRootForGui() {
    try {
        fs::path p = fs::current_path();
        for(int i = 0; i < 5; ++i) {
            if(fs::exists(p / "CMakeLists.txt") && fs::exists(p / "src")) return p;
            if(!p.has_parent_path()) break;
            p = p.parent_path();
        }
    } catch (...) {}
    return fs::current_path();
}

static fs::path ApiConfigPath() {
    return DetectWorkspaceRootForGui() / API_CONFIG_FILE;
}

static fs::path ModelsDir() {
    fs::path appModels = AppDir() / "models";
    try {
        if(fs::exists(appModels)) return appModels;
    } catch (...) {}
    return DetectWorkspaceRootForGui() / "models";
}

static std::string TrimString(const std::string& text) {
    size_t first = 0;
    while(first < text.size() && isspace((unsigned char)text[first])) first++;
    size_t last = text.size();
    while(last > first && isspace((unsigned char)text[last - 1])) last--;
    return text.substr(first, last - first);
}

static std::string MakeChatTitle(const std::string& text) {
    std::string title = TrimString(text);
    for(char& c : title) {
        if(c == '\r' || c == '\n' || c == '\t') c = ' ';
    }
    try {
        title = std::regex_replace(title, std::regex("\\s+"), " ");
    } catch (...) {}
    if(title.size() > 42) title = title.substr(0, 39) + "...";
    return title.empty() ? "New chat" : title;
}

static std::vector<fs::path> ListLocalModels() {
    std::vector<fs::path> out;
    try {
        fs::path dir = ModelsDir();
        if(fs::exists(dir)) {
            for(const auto& e : fs::directory_iterator(dir)) {
                if(e.is_regular_file() && e.path().extension() == ".gguf") out.push_back(e.path());
            }
        }
    } catch (...) {}
    return out;
}

static std::string QuoteCommandArg(const std::string& value) {
    std::string out = "\"";
    for(char c : value) {
        if(c == '"') out += "\\\"";
        else out += c;
    }
    out += "\"";
    return out;
}

static fs::path AgentExePath() {
    fs::path besideGui = AppDir() / "my_agent.exe";
    try {
        if(fs::exists(besideGui)) return besideGui;
    } catch (...) {}
    return "my_agent.exe";
}

static std::string ResolveLocalModelPathForLaunch() {
    if(g_localModelPath.empty()) return std::string();
    fs::path p = g_localModelPath;
    if(p.is_absolute()) return p.string();
    fs::path appRelative = AppDir() / p;
    try {
        if(fs::exists(appRelative)) return appRelative.string();
    } catch (...) {}
    fs::path workspaceRelative = DetectWorkspaceRootForGui() / p;
    try {
        if(fs::exists(workspaceRelative)) return workspaceRelative.string();
    } catch (...) {}
    return p.string();
}

static std::string DefaultModelFilenameFromUrl(const std::string& url) {
    std::string s = url;
    size_t q = s.find('?');
    if(q != std::string::npos) s = s.substr(0,q);
    size_t slash = s.find_last_of("/\\");
    std::string name = slash == std::string::npos ? s : s.substr(slash + 1);
    name = TrimString(name);
    if(name.empty() || name.find(".gguf") == std::string::npos) name = "model.gguf";
    return name;
}

static void StartChatWithTitle(const std::string& title) {
    g_chatList.insert(g_chatList.begin(), title);
    g_chatCodeContents.insert(g_chatCodeContents.begin(), std::string());
    g_chatTranscripts.insert(g_chatTranscripts.begin(), std::string());
    g_chatExpanded.insert(g_chatExpanded.begin(), true);
    g_chatFiles.insert(g_chatFiles.begin(), std::vector<ChatFileEntry>());
    g_selChat = 0;
    g_selFile = -1;
    SaveMemory();
}

static void EnsureActiveChatForMessage(const std::string& text) {
    if(g_selChat < 0 || g_selChat >= (int)g_chatList.size()) {
        StartChatWithTitle(MakeChatTitle(text));
        return;
    }
    if(g_chatList[g_selChat] == "New chat") {
        g_chatList[g_selChat] = MakeChatTitle(text);
        SaveMemory();
    }
}

static fs::path FindFirstMatchingFile(const std::string& key) {
    try {
        const std::string lower_key = [&]{ std::string s=key; for(auto &c:s) c=(char)tolower((unsigned char)c); return s;}();
        const fs::path root = fs::current_path();
        int max_checks = 2000;
        for (auto it = fs::recursive_directory_iterator(root); it != fs::recursive_directory_iterator(); ++it) {
            if (--max_checks <= 0) break;
            try {
                if (!it->is_regular_file()) continue;
                std::string name = it->path().filename().string();
                std::string low = name; for (auto &c:low) c=(char)tolower((unsigned char)c);
                if (low.find(lower_key) != std::string::npos) return it->path();
            } catch (...) { continue; }
        }
    } catch (...) {}
    return fs::path();
}

static std::vector<std::string> ExtractFilenameCandidates(const std::string &text) {
    std::vector<std::string> out;
    try {
        // FIX: also match filenames with path separators (portfolio/index.html)
        std::regex r(R"(([\w\-./\\]+\.(?:html|htm|py|js|jsx|ts|tsx|cpp|c|h|hpp|txt|md|css|json|doc|docx|pdf|ppt|pptx)))", std::regex::icase);
        auto begin = std::sregex_iterator(text.begin(), text.end(), r);
        auto end = std::sregex_iterator();
        for (auto it = begin; it != end; ++it) {
            std::string candidate = it->str();
            // Skip if it looks like a CSS property value (e.g. "0.1)" or "10px")
            if (candidate.size() < 3) continue;
            // Must have at least one letter before the dot
            size_t dot = candidate.rfind('.');
            if (dot == 0) continue;
            out.push_back(candidate);
        }
    } catch (...) {}
    return out;
}

// ── FIX-A: Extract filename from "create: PATH content:" pattern ──────────────
static std::vector<std::string> ExtractCreateFilenames(const std::string& text) {
    std::vector<std::string> out;
    std::string lower = text;
    for (auto& c : lower) c = (char)tolower((unsigned char)c);
    size_t search_from = 0;
    while (true) {
        size_t cr = lower.find("create:", search_from);
        if (cr == std::string::npos) break;
        size_t fn_start = cr + 7;
        while (fn_start < text.size() && (text[fn_start]==' '||text[fn_start]=='\t')) fn_start++;
        // Filename ends at whitespace
        size_t fn_end = fn_start;
        while (fn_end < text.size() && text[fn_end]!=' ' && text[fn_end]!='\t' &&
               text[fn_end]!='\n' && text[fn_end]!='\r') fn_end++;
        if (fn_end > fn_start) {
            std::string fn = text.substr(fn_start, fn_end - fn_start);
            // Must look like a file (has an extension)
            if (fn.find('.') != std::string::npos) {
                out.push_back(fn);
            }
        }
        search_from = fn_end;
    }
    return out;
}

static void EnsureChatVectors() {
    while(g_chatCodeContents.size() < g_chatList.size()) g_chatCodeContents.push_back(std::string());
    while(g_chatTranscripts.size() < g_chatList.size()) g_chatTranscripts.push_back(std::string());
    while(g_chatExpanded.size() < g_chatList.size()) g_chatExpanded.push_back(true);
    while(g_chatFiles.size() < g_chatList.size()) g_chatFiles.push_back(std::vector<ChatFileEntry>());
}

static void AppendChatTranscript(const std::string& text) {
    EnsureChatVectors();
    if(g_renderingMemory) return;
    if(g_selChat >= 0 && g_selChat < (int)g_chatTranscripts.size()) {
        g_chatTranscripts[g_selChat] += text;
    }
}

static std::string FileDisplayName(const std::string& candidate, const fs::path& resolved) {
    fs::path p = !resolved.empty() ? resolved : fs::path(candidate);
    std::string name = p.filename().string();
    return name.empty() ? candidate : name;
}

static void AddChatFile(int chatIdx, const std::string& candidate, const fs::path& resolved, const std::string& preview = std::string()) {
    EnsureChatVectors();
    if(chatIdx < 0 || chatIdx >= (int)g_chatFiles.size()) return;
    std::string label = FileDisplayName(candidate, resolved);
    for(auto& f : g_chatFiles[chatIdx]) {
        if(f.label == label) {
            if(!resolved.empty()) f.path = resolved;
            if(!preview.empty()) f.preview = preview;
            SaveMemory();
            return;
        }
    }
    g_chatFiles[chatIdx].push_back({label, resolved, preview});
    SaveMemory();
}

static int FindChatFileIndex(int chatIdx, const std::string& filename) {
    EnsureChatVectors();
    if(chatIdx < 0 || chatIdx >= (int)g_chatFiles.size()) return -1;
    const std::string label = fs::path(filename).filename().string();
    for(int i = 0; i < (int)g_chatFiles[chatIdx].size(); ++i) {
        if(g_chatFiles[chatIdx][i].label == label) return i;
    }
    return -1;
}

// ── RichEdit helpers ──────────────────────────────────────────────────────────
static std::string GetCodePanelText() {
    int len = GetWindowTextLengthA(g_code);
    if(len <= 0) return std::string();
    std::string text((size_t)len + 1, '\0');
    GetWindowTextA(g_code, text.data(), len + 1);
    text.resize((size_t)len);
    return text;
}

static std::string ExtensionWithoutDot(const std::string& filename) {
    std::string ext = fs::path(filename).extension().string();
    if(!ext.empty() && ext[0] == '.') ext.erase(ext.begin());
    return ext;
}

static std::string LowerExt(const std::string& filename) {
    std::string ext = fs::path(filename).extension().string();
    for(auto& c : ext) c = (char)tolower((unsigned char)c);
    return ext;
}

static bool IsDocumentFile(const std::string& filename) {
    const std::string ext = LowerExt(filename);
    return ext == ".doc" || ext == ".docx" || ext == ".pdf" ||
           ext == ".ppt" || ext == ".pptx";
}

static bool ChooseSavePath(HWND owner, const ChatFileEntry& f, fs::path& target, std::string& error) {
    fs::path initial = !f.path.empty() ? f.path : DetectWorkspaceRootForGui() / f.label;
    std::string initialPath = initial.string();
    std::vector<char> fileBuf(4096, '\0');
    strncpy_s(fileBuf.data(), fileBuf.size(), initialPath.c_str(), _TRUNCATE);

    std::string initialDir;
    try {
        fs::path dir = initial.has_parent_path() ? initial.parent_path() : DetectWorkspaceRootForGui();
        initialDir = dir.string();
    } catch (...) {}

    std::string defExt = ExtensionWithoutDot(f.label);
    const char filter[] =
        "Documents (*.doc;*.docx;*.pdf;*.ppt;*.pptx)\0*.doc;*.docx;*.pdf;*.ppt;*.pptx\0"
        "Web files (*.html;*.css;*.js)\0*.html;*.htm;*.css;*.js\0"
        "Code files (*.cpp;*.h;*.hpp;*.py;*.ts;*.tsx;*.jsx)\0*.cpp;*.c;*.h;*.hpp;*.py;*.ts;*.tsx;*.jsx\0"
        "Text files (*.txt;*.md;*.json)\0*.txt;*.md;*.json\0"
        "All files (*.*)\0*.*\0";

    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = filter;
    ofn.lpstrFile = fileBuf.data();
    ofn.nMaxFile = (DWORD)fileBuf.size();
    ofn.lpstrInitialDir = initialDir.empty() ? nullptr : initialDir.c_str();
    ofn.lpstrDefExt = defExt.empty() ? nullptr : defExt.c_str();
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = IsDocumentFile(f.label) ? "Save document file" : "Save code file";

    if(GetSaveFileNameA(&ofn)) {
        target = fs::path(fileBuf.data());
        return true;
    }

    DWORD dlgError = CommDlgExtendedError();
    if(dlgError == 0) {
        error.clear();
    } else {
        error = "Save dialog failed (" + std::to_string(dlgError) + ").";
    }
    return false;
}

static bool SaveSelectedCodeFile(std::string& savedPath, std::string& error) {
    EnsureChatVectors();
    if(g_selChat < 0 || g_selChat >= (int)g_chatFiles.size() ||
       g_selFile < 0 || g_selFile >= (int)g_chatFiles[g_selChat].size()) {
        error = "Select a file tab before saving.";
        return false;
    }

    ChatFileEntry& f = g_chatFiles[g_selChat][g_selFile];
    std::string content = IsDocumentFile(f.label) && !f.preview.empty()
        ? f.preview
        : GetCodePanelText();
    if(content.empty() && !f.preview.empty()) content = f.preview;
    if(content.empty()) {
        error = "No code content to save.";
        return false;
    }

    fs::path target;
    if(!ChooseSavePath(g_wnd, f, target, error)) return false;
    try {
        if(target.has_parent_path()) fs::create_directories(target.parent_path());
        std::ofstream out(target, std::ios::binary | std::ios::trunc);
        if(!out) {
            error = "Could not open file for writing.";
            return false;
        }
        out << content;
        out.close();
        if(!out) {
            error = "Could not finish writing file.";
            return false;
        }
        f.path = target;
        f.preview = content;
        savedPath = target.string();
        SaveMemory();
        return true;
    } catch (const std::exception& e) {
        error = e.what();
        return false;
    } catch (...) {
        error = "Unknown save error.";
        return false;
    }
}

static std::string HexByte(unsigned char c) {
    const char* hex = "0123456789ABCDEF";
    std::string out;
    out += hex[(c >> 4) & 0x0F];
    out += hex[c & 0x0F];
    return out;
}

static std::string MemoryEncode(const std::string& text) {
    std::string out;
    for(unsigned char c : text) {
        if(c == '%' || c == '\t' || c == '\r' || c == '\n') {
            out += "%";
            out += HexByte(c);
        } else {
            out += (char)c;
        }
    }
    return out;
}

static int HexValue(char c) {
    if(c >= '0' && c <= '9') return c - '0';
    if(c >= 'A' && c <= 'F') return c - 'A' + 10;
    if(c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static std::string MemoryDecode(const std::string& text) {
    std::string out;
    for(size_t i = 0; i < text.size(); ++i) {
        if(text[i] == '%' && i + 2 < text.size()) {
            int hi = HexValue(text[i + 1]);
            int lo = HexValue(text[i + 2]);
            if(hi >= 0 && lo >= 0) {
                out += (char)((hi << 4) | lo);
                i += 2;
                continue;
            }
        }
        out += text[i];
    }
    return out;
}

static std::vector<std::string> SplitTabs(const std::string& line) {
    std::vector<std::string> parts;
    size_t start = 0;
    while(true) {
        size_t pos = line.find('\t', start);
        if(pos == std::string::npos) {
            parts.push_back(line.substr(start));
            break;
        }
        parts.push_back(line.substr(start, pos - start));
        start = pos + 1;
    }
    return parts;
}

static void ApplyApiProviderPreset(const std::string& provider, bool overwriteFields) {
    g_apiProvider = provider.empty() ? "chatgpt" : provider;
    if(!overwriteFields) return;
    if(g_apiProvider == "gemini") {
        g_apiModel = "gemini-2.0-flash";
        g_apiUrl = "https://generativelanguage.googleapis.com/v1beta/models/gemini-2.0-flash:generateContent";
    } else if(g_apiProvider == "deepseek") {
        g_apiModel = "deepseek-chat";
        g_apiUrl = "https://api.deepseek.com/chat/completions";
    } else if(g_apiProvider == "custom") {
        if(g_apiModel.empty()) g_apiModel = "model-name";
        if(g_apiUrl.empty()) g_apiUrl = "https://api.example.com/v1/chat/completions";
    } else {
        g_apiProvider = "chatgpt";
        g_apiModel = "gpt-4o-mini";
        g_apiUrl = "https://api.openai.com/v1/chat/completions";
    }
}

static void SaveApiConfig() {
    try {
        std::ofstream out(API_CONFIG_FILE, std::ios::trunc);
        if(!out) return;
        out << "LDRAGO_API_CONFIG_V1\n";
        out << "PROVIDER\t" << MemoryEncode(g_apiProvider) << "\n";
        out << "MODEL\t" << MemoryEncode(g_apiModel) << "\n";
        out << "URL\t" << MemoryEncode(g_apiUrl) << "\n";
        out << "KEY\t" << MemoryEncode(g_apiKey) << "\n";
        out << "LOCAL_MODEL\t" << MemoryEncode(g_localModelPath) << "\n";
        out << "ONLINE\t" << (g_onlineMode ? "1" : "0") << "\n";
    } catch (...) {}
}

static void LoadApiConfig() {
    try {
        std::ifstream in(API_CONFIG_FILE);
        if(!in) {
            ApplyApiProviderPreset(g_apiProvider, true);
            return;
        }
        std::string line;
        std::getline(in, line);
        if(!line.empty() && line.back() == '\r') line.pop_back();
        if(line != "LDRAGO_API_CONFIG_V1") {
            ApplyApiProviderPreset(g_apiProvider, true);
            return;
        }
        while(std::getline(in, line)) {
            if(!line.empty() && line.back() == '\r') line.pop_back();
            auto parts = SplitTabs(line);
            if(parts.size() < 2) continue;
            if(parts[0] == "PROVIDER") g_apiProvider = MemoryDecode(parts[1]);
            else if(parts[0] == "MODEL") g_apiModel = MemoryDecode(parts[1]);
            else if(parts[0] == "URL") g_apiUrl = MemoryDecode(parts[1]);
            else if(parts[0] == "KEY") g_apiKey = MemoryDecode(parts[1]);
            else if(parts[0] == "LOCAL_MODEL") g_localModelPath = MemoryDecode(parts[1]);
            else if(parts[0] == "ONLINE") g_onlineMode = parts[1] == "1";
        }
        ApplyApiProviderPreset(g_apiProvider, false);
        if(g_apiProvider == "gemini" && g_apiModel == "gemini-1.5-flash") {
            g_apiModel = "gemini-2.0-flash";
            SaveApiConfig();
        }
        if(g_apiProvider == "gemini" &&
           (g_apiUrl.empty() || g_apiUrl.find("/openai/") != std::string::npos)) {
            if(g_apiModel.empty()) g_apiModel = "gemini-2.0-flash";
            g_apiUrl = "https://generativelanguage.googleapis.com/v1beta/models/" + g_apiModel + ":generateContent";
            SaveApiConfig();
        }
        if(g_apiModel.empty() || g_apiUrl.empty()) ApplyApiProviderPreset(g_apiProvider, true);
        if(g_localModelPath.empty()) g_localModelPath = "models/phi31.gguf";
    } catch (...) {
        ApplyApiProviderPreset(g_apiProvider, true);
        if(g_localModelPath.empty()) g_localModelPath = "models/phi31.gguf";
    }
}

static void SaveMemory() {
    if(g_loadingMemory) return;
    try {
        std::ofstream out(MEMORY_FILE, std::ios::trunc);
        if(!out) return;
        out << "LDRAGO_MEMORY_V1\n";
        int saved = 0;
        for(size_t i = 0; i < g_chatList.size() && saved < 50; ++i) {
            bool hasTranscript = i < g_chatTranscripts.size() && !g_chatTranscripts[i].empty();
            bool hasCode = i < g_chatCodeContents.size() && !g_chatCodeContents[i].empty();
            bool hasFiles = i < g_chatFiles.size() && !g_chatFiles[i].empty();
            if(g_chatList[i] == "New chat" && !hasTranscript && !hasCode && !hasFiles) continue;
            out << "CHAT\t" << MemoryEncode(g_chatList[i]) << "\n";
            if(hasTranscript) {
                out << "TRANSCRIPT\t" << MemoryEncode(g_chatTranscripts[i]) << "\n";
            }
            if(hasCode) {
                out << "CODE\t" << MemoryEncode(g_chatCodeContents[i]) << "\n";
            }
            if(i < g_chatFiles.size()) {
                for(const auto& f : g_chatFiles[i]) {
                    out << "FILE\t" << MemoryEncode(f.label) << "\t"
                        << MemoryEncode(f.path.string()) << "\t"
                        << MemoryEncode(f.preview) << "\n";
                }
            }
            out << "END\n";
            saved++;
        }
    } catch (...) {}
}

static void LoadMemory() {
    g_loadingMemory = true;
    try {
        std::ifstream in(MEMORY_FILE);
        if(!in) {
            g_loadingMemory = false;
            return;
        }
        std::string line;
        std::getline(in, line);
        if(!line.empty() && line.back() == '\r') line.pop_back();
        if(line != "LDRAGO_MEMORY_V1") {
            g_loadingMemory = false;
            return;
        }
        g_chatList.clear();
        g_chatCodeContents.clear();
        g_chatTranscripts.clear();
        g_chatExpanded.clear();
        g_chatFiles.clear();

        int current = -1;
        while(std::getline(in, line)) {
            if(!line.empty() && line.back() == '\r') line.pop_back();
            auto parts = SplitTabs(line);
            if(parts.empty()) continue;
            if(parts[0] == "CHAT" && parts.size() >= 2) {
                g_chatList.push_back(MemoryDecode(parts[1]));
                g_chatCodeContents.push_back(std::string());
                g_chatTranscripts.push_back(std::string());
                g_chatExpanded.push_back(true);
                g_chatFiles.push_back(std::vector<ChatFileEntry>());
                current = (int)g_chatList.size() - 1;
            } else if(parts[0] == "TRANSCRIPT" && parts.size() >= 2 && current >= 0) {
                g_chatTranscripts[current] = MemoryDecode(parts[1]);
            } else if(parts[0] == "CODE" && parts.size() >= 2 && current >= 0) {
                g_chatCodeContents[current] = MemoryDecode(parts[1]);
            } else if(parts[0] == "FILE" && parts.size() >= 3 && current >= 0) {
                std::string label = MemoryDecode(parts[1]);
                fs::path path = MemoryDecode(parts[2]);
                std::string preview = parts.size() >= 4 ? MemoryDecode(parts[3]) : std::string();
                if(path.empty()) path = FindFirstMatchingFile(label);
                g_chatFiles[current].push_back({label, path, preview});
            } else if(parts[0] == "END") {
                current = -1;
            }
        }
        g_selChat = -1;
        g_selFile = -1;
    } catch (...) {}
    g_loadingMemory = false;
}

static void RE_Append(HWND h, const char* txt, COLORREF c, bool bold=false, int sz=14) {
    GETTEXTLENGTHEX gtl={GTL_DEFAULT,CP_ACP};
    LRESULT len = SendMessageA(h,EM_GETTEXTLENGTHEX,(WPARAM)&gtl,0);
    SendMessageA(h,EM_SETSEL,len,len);
    CHARFORMAT2A cf={};
    cf.cbSize=sizeof(cf);
    cf.dwMask=CFM_COLOR|CFM_SIZE|CFM_BOLD|CFM_FACE;
    cf.crTextColor=c; cf.yHeight=sz*20;
    cf.dwEffects=bold?CFE_BOLD:0;
    strcpy_s(cf.szFaceName, bold?"Segoe UI Semibold":"Segoe UI");
    SendMessageA(h,EM_SETCHARFORMAT,SCF_SELECTION,(LPARAM)&cf);
    SendMessageA(h,EM_REPLACESEL,FALSE,(LPARAM)txt);
}
static void RE_AppendMono(HWND h, const char* txt, COLORREF c) {
    GETTEXTLENGTHEX gtl={GTL_DEFAULT,CP_ACP};
    LRESULT len = SendMessageA(h,EM_GETTEXTLENGTHEX,(WPARAM)&gtl,0);
    SendMessageA(h,EM_SETSEL,len,len);
    CHARFORMAT2A cf={};
    cf.cbSize=sizeof(cf);
    cf.dwMask=CFM_COLOR|CFM_SIZE|CFM_FACE;
    cf.crTextColor=c; cf.yHeight=13*20;
    strcpy_s(cf.szFaceName,"Consolas");
    SendMessageA(h,EM_SETCHARFORMAT,SCF_SELECTION,(LPARAM)&cf);
    SendMessageA(h,EM_REPLACESEL,FALSE,(LPARAM)txt);
}
static void RE_ScrollBot(HWND h){SendMessageA(h,WM_VSCROLL,SB_BOTTOM,0);}
static void RE_Clear(HWND h){SetWindowTextA(h,"");}

static void RenderChatTranscript(int chatIdx) {
    EnsureChatVectors();
    g_renderingMemory = true;
    RE_Clear(g_chat);
    if(chatIdx >= 0 && chatIdx < (int)g_chatTranscripts.size() &&
       !g_chatTranscripts[chatIdx].empty()) {
        RE_Append(g_chat,g_chatTranscripts[chatIdx].c_str(),CT_MAIN,false,14);
    } else if(chatIdx >= 0 && chatIdx < (int)g_chatList.size()) {
        RE_Append(g_chat,("\n  " + g_chatList[chatIdx] + "\n").c_str(),CT_DIM,false,13);
    }
    RE_ScrollBot(g_chat);
    g_renderingMemory = false;
}

static void DeleteSelectedChat() {
    EnsureChatVectors();
    if(g_selChat < 0 || g_selChat >= (int)g_chatList.size()) return;

    int old = g_selChat;
    g_chatList.erase(g_chatList.begin() + old);
    if(old < (int)g_chatCodeContents.size()) g_chatCodeContents.erase(g_chatCodeContents.begin() + old);
    if(old < (int)g_chatTranscripts.size()) g_chatTranscripts.erase(g_chatTranscripts.begin() + old);
    if(old < (int)g_chatExpanded.size()) g_chatExpanded.erase(g_chatExpanded.begin() + old);
    if(old < (int)g_chatFiles.size()) g_chatFiles.erase(g_chatFiles.begin() + old);

    g_selFile = -1;
    g_pendingFileName.clear();
    g_activeCodeBlock.clear();
    g_inCodeBlock = false;
    KillTimer(g_wnd,TID_TYPE);
    g_twActive = false;
    g_twLabelPrinted = false;
    g_twTarget.clear();
    g_twPos = 0;

    if(g_chatList.empty()) {
        g_selChat = -1;
        RE_Clear(g_chat);
        RE_Clear(g_code);
    } else {
        g_selChat = old < (int)g_chatList.size() ? old : (int)g_chatList.size() - 1;
        RenderChatTranscript(g_selChat);
        LoadCodePreview(g_selChat);
    }
    SaveMemory();
}

static void RebuildBrushes() {
    if(g_brMain)  DeleteObject(g_brMain);
    if(g_brSide)  DeleteObject(g_brSide);
    if(g_brInput) DeleteObject(g_brInput);
    if(g_brCode)  DeleteObject(g_brCode);
    g_brMain  = CreateSolidBrush(CB_MAIN);
    g_brSide  = CreateSolidBrush(CB_SIDE);
    g_brInput = CreateSolidBrush(CB_INPUT);
    g_brCode  = CreateSolidBrush(CB_CODE);
    if(g_chat) SendMessageA(g_chat,EM_SETBKGNDCOLOR,0,(LPARAM)CB_MAIN);
    if(g_code) SendMessageA(g_code,EM_SETBKGNDCOLOR,0,(LPARAM)CB_CODE);
}

// ── Chat output helpers ───────────────────────────────────────────────────────
enum {
    API_PROVIDER=3101, API_KEY=3102, API_MODEL=3103, API_URL=3104,
    API_SAVE=3105, API_LOCAL=3106, API_CANCEL=3107,
    LOCAL_MODELS=3201, LOCAL_PATH=3202, LOCAL_BROWSE=3203, LOCAL_URL=3204,
    LOCAL_FILE=3205, LOCAL_DOWNLOAD=3206, LOCAL_USE=3207, LOCAL_API=3208,
    LOCAL_CANCEL=3209, LOCAL_REFRESH=3210
};

struct ApiDialogState {
    HWND provider=0, key=0, model=0, url=0;
    bool useApi=false;
};

struct LocalDialogState {
    HWND models=0, path=0, url=0, file=0;
    bool useLocal=false;
    bool openApi=false;
};

static std::string GetWindowTextString(HWND h) {
    int len = GetWindowTextLengthA(h);
    std::string text(len + 1, '\0');
    if(len > 0) GetWindowTextA(h, text.data(), len + 1);
    text.resize(len);
    return text;
}

static int ProviderIndex(const std::string& provider) {
    if(provider == "gemini") return 1;
    if(provider == "deepseek") return 2;
    if(provider == "custom") return 3;
    return 0;
}

static void FillLocalModels(LocalDialogState* st) {
    SendMessageA(st->models, CB_RESETCONTENT, 0, 0);
    auto models = ListLocalModels();
    int selected = -1;
    for(int i = 0; i < (int)models.size(); ++i) {
        std::string p = models[i].string();
        int idx = (int)SendMessageA(st->models, CB_ADDSTRING, 0, (LPARAM)p.c_str());
        if(p == g_localModelPath) selected = idx;
    }
    if(selected >= 0) SendMessageA(st->models, CB_SETCURSEL, selected, 0);
    SetWindowTextA(st->path, g_localModelPath.c_str());
}

static bool BrowseForModel(HWND owner, std::string& modelPath) {
    std::vector<char> buf(4096, '\0');
    strncpy_s(buf.data(), buf.size(), g_localModelPath.c_str(), _TRUNCATE);
    std::string initialDir = ModelsDir().string();
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = "GGUF models (*.gguf)\0*.gguf\0All files (*.*)\0*.*\0";
    ofn.lpstrFile = buf.data();
    ofn.nMaxFile = (DWORD)buf.size();
    ofn.lpstrInitialDir = initialDir.c_str();
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = "Select local GGUF model";
    if(!GetOpenFileNameA(&ofn)) return false;
    modelPath = buf.data();
    return true;
}

static bool DownloadModelFromDialog(HWND owner, LocalDialogState* st, std::string& outPath, std::string& error) {
    std::string url = TrimString(GetWindowTextString(st->url));
    std::string file = TrimString(GetWindowTextString(st->file));
    if(url.empty()) {
        error = "Paste a model download URL first.";
        return false;
    }
    if(file.empty()) file = DefaultModelFilenameFromUrl(url);
    if(fs::path(file).extension().string() != ".gguf") file += ".gguf";

    fs::path target = ModelsDir() / fs::path(file).filename();
    try {
        fs::create_directories(target.parent_path());
    } catch (const std::exception& e) {
        error = e.what();
        return false;
    }

    SetWindowTextA(owner, "Downloading model...");
    HRESULT hr = URLDownloadToFileA(NULL, url.c_str(), target.string().c_str(), 0, NULL);
    SetWindowTextA(owner, "Local Model Settings");
    if(FAILED(hr)) {
        error = "Download failed. Check the URL and internet connection.";
        return false;
    }
    outPath = target.string();
    return true;
}

static LRESULT CALLBACK LocalDialogProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    LocalDialogState* st = (LocalDialogState*)GetWindowLongPtrA(h, GWLP_USERDATA);
    switch(m) {
    case WM_CREATE: {
        st = (LocalDialogState*)((CREATESTRUCTA*)l)->lpCreateParams;
        SetWindowLongPtrA(h, GWLP_USERDATA, (LONG_PTR)st);
        HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        auto mk=[&](const char* cls,const char* txt,DWORD style,int x,int y,int ww,int hh,int id)->HWND{
            HWND c=CreateWindowA(cls,txt,WS_CHILD|WS_VISIBLE|style,x,y,ww,hh,h,(HMENU)(UINT_PTR)id,GetModuleHandle(NULL),NULL);
            SendMessage(c,WM_SETFONT,(WPARAM)font,TRUE);
            return c;
        };
        mk("STATIC","Installed models",0,18,18,110,20,0);
        st->models = mk("COMBOBOX","",CBS_DROPDOWNLIST|WS_VSCROLL,130,16,400,160,LOCAL_MODELS);
        mk("STATIC","Model path",0,18,58,110,20,0);
        st->path = mk("EDIT","",WS_BORDER|ES_AUTOHSCROLL,130,56,322,24,LOCAL_PATH);
        mk("BUTTON","Browse",0,462,55,68,26,LOCAL_BROWSE);
        mk("STATIC","Download URL",0,18,102,110,20,0);
        st->url = mk("EDIT","",WS_BORDER|ES_AUTOHSCROLL,130,100,400,24,LOCAL_URL);
        mk("STATIC","Save as",0,18,140,110,20,0);
        st->file = mk("EDIT","model.gguf",WS_BORDER|ES_AUTOHSCROLL,130,138,248,24,LOCAL_FILE);
        mk("BUTTON","Download",0,388,137,82,26,LOCAL_DOWNLOAD);
        mk("BUTTON","Refresh",0,478,137,52,26,LOCAL_REFRESH);
        mk("STATIC","Paste a direct .gguf URL. Download saves into the models folder, then selects it.",
           0,18,178,512,34,0);
        mk("BUTTON","Use Local",BS_DEFPUSHBUTTON,130,230,92,28,LOCAL_USE);
        mk("BUTTON","Online API",0,232,230,92,28,LOCAL_API);
        mk("BUTTON","Cancel",0,334,230,82,28,LOCAL_CANCEL);
        FillLocalModels(st);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(w);
        if(id == LOCAL_MODELS && HIWORD(w) == CBN_SELCHANGE && st) {
            int idx = (int)SendMessageA(st->models,CB_GETCURSEL,0,0);
            if(idx >= 0) {
                char buf[4096]{};
                SendMessageA(st->models,CB_GETLBTEXT,idx,(LPARAM)buf);
                SetWindowTextA(st->path,buf);
            }
            return 0;
        }
        if(id == LOCAL_BROWSE && st) {
            std::string path;
            if(BrowseForModel(h,path)) SetWindowTextA(st->path,path.c_str());
            return 0;
        }
        if(id == LOCAL_REFRESH && st) {
            FillLocalModels(st);
            return 0;
        }
        if(id == LOCAL_URL && HIWORD(w) == EN_KILLFOCUS && st) {
            std::string file = TrimString(GetWindowTextString(st->file));
            if(file.empty() || file == "model.gguf") {
                std::string name = DefaultModelFilenameFromUrl(GetWindowTextString(st->url));
                SetWindowTextA(st->file,name.c_str());
            }
            return 0;
        }
        if(id == LOCAL_DOWNLOAD && st) {
            std::string path, error;
            if(DownloadModelFromDialog(h,st,path,error)) {
                g_localModelPath = path;
                SetWindowTextA(st->path,path.c_str());
                FillLocalModels(st);
                MessageBoxA(h,"Model downloaded and selected.","Local model",MB_OK|MB_ICONINFORMATION);
            } else {
                MessageBoxA(h,error.c_str(),"Download failed",MB_OK|MB_ICONERROR);
            }
            return 0;
        }
        if(id == LOCAL_USE && st) {
            g_localModelPath = TrimString(GetWindowTextString(st->path));
            if(g_localModelPath.empty()) {
                MessageBoxA(h,"Select or download a GGUF model first.","Local model",MB_OK|MB_ICONWARNING);
                return 0;
            }
            g_onlineMode = false;
            SaveApiConfig();
            st->useLocal = true;
            DestroyWindow(h);
            return 0;
        }
        if(id == LOCAL_API && st) {
            st->openApi = true;
            DestroyWindow(h);
            return 0;
        }
        if(id == LOCAL_CANCEL && st) {
            DestroyWindow(h);
            return 0;
        }
        break;
    }
    case WM_CLOSE:
        DestroyWindow(h);
        return 0;
    }
    return DefWindowProcA(h,m,w,l);
}

static int ShowLocalModelDialog(HWND parent) {
    static bool registered = false;
    if(!registered) {
        WNDCLASSA wc{};
        wc.lpfnWndProc = LocalDialogProc;
        wc.hInstance = GetModuleHandle(NULL);
        wc.lpszClassName = "LdragoLocalModelSettings";
        wc.hCursor = LoadCursor(NULL,IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
        RegisterClassA(&wc);
        registered = true;
    }
    LocalDialogState st;
    RECT pr{}; GetWindowRect(parent,&pr);
    int ww=560, hh=310;
    int x=pr.left + ((pr.right-pr.left)-ww)/2;
    int y=pr.top + ((pr.bottom-pr.top)-hh)/2;
    HWND dlg = CreateWindowExA(WS_EX_DLGMODALFRAME,"LdragoLocalModelSettings","Local Model Settings",
        WS_POPUP|WS_CAPTION|WS_SYSMENU,x,y,ww,hh,parent,NULL,GetModuleHandle(NULL),&st);
    if(!dlg) return 0;
    EnableWindow(parent,FALSE);
    ShowWindow(dlg,SW_SHOW);
    UpdateWindow(dlg);
    MSG msg{};
    while(IsWindow(dlg) && GetMessage(&msg,NULL,0,0)) {
        if(!IsDialogMessageA(dlg,&msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    EnableWindow(parent,TRUE);
    SetForegroundWindow(parent);
    if(st.openApi) return 2;
    return st.useLocal ? 1 : 0;
}

static std::string ProviderFromIndex(int idx) {
    if(idx == 1) return "gemini";
    if(idx == 2) return "deepseek";
    if(idx == 3) return "custom";
    return "chatgpt";
}

static void FillApiDialogFields(ApiDialogState* st) {
    SendMessageA(st->provider, CB_SETCURSEL, ProviderIndex(g_apiProvider), 0);
    SetWindowTextA(st->key, g_apiKey.c_str());
    SetWindowTextA(st->model, g_apiModel.c_str());
    SetWindowTextA(st->url, g_apiUrl.c_str());
}

static LRESULT CALLBACK ApiDialogProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    ApiDialogState* st = (ApiDialogState*)GetWindowLongPtrA(h, GWLP_USERDATA);
    switch(m) {
    case WM_CREATE: {
        st = (ApiDialogState*)((CREATESTRUCTA*)l)->lpCreateParams;
        SetWindowLongPtrA(h, GWLP_USERDATA, (LONG_PTR)st);
        HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        auto mk=[&](const char* cls,const char* txt,DWORD style,int x,int y,int ww,int hh,int id)->HWND{
            HWND c=CreateWindowA(cls,txt,WS_CHILD|WS_VISIBLE|style,x,y,ww,hh,h,(HMENU)(UINT_PTR)id,GetModuleHandle(NULL),NULL);
            SendMessage(c,WM_SETFONT,(WPARAM)font,TRUE);
            return c;
        };
        mk("STATIC","Provider",0,18,18,90,20,0);
        st->provider = mk("COMBOBOX","",CBS_DROPDOWNLIST,120,16,250,120,API_PROVIDER);
        for(const char* p : {"ChatGPT / OpenAI","Gemini","DeepSeek","Custom OpenAI-compatible"})
            SendMessageA(st->provider,CB_ADDSTRING,0,(LPARAM)p);
        mk("STATIC","API key",0,18,58,90,20,0);
        st->key = mk("EDIT","",WS_BORDER|ES_PASSWORD|ES_AUTOHSCROLL,120,56,330,24,API_KEY);
        mk("STATIC","Model",0,18,96,90,20,0);
        st->model = mk("EDIT","",WS_BORDER|ES_AUTOHSCROLL,120,94,330,24,API_MODEL);
        mk("STATIC","Endpoint",0,18,134,90,20,0);
        st->url = mk("EDIT","",WS_BORDER|ES_AUTOHSCROLL,120,132,330,24,API_URL);
        mk("STATIC","Endpoint is for the app to POST requests, not a browser website. Saved locally.",
           0,18,170,432,34,0);
        mk("BUTTON","Save && Use API",BS_DEFPUSHBUTTON,120,218,110,28,API_SAVE);
        mk("BUTTON","Use Local",0,240,218,92,28,API_LOCAL);
        mk("BUTTON","Cancel",0,342,218,82,28,API_CANCEL);
        FillApiDialogFields(st);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(w);
        if(id == API_PROVIDER && HIWORD(w) == CBN_SELCHANGE && st) {
            int idx = (int)SendMessageA(st->provider,CB_GETCURSEL,0,0);
            g_apiProvider = ProviderFromIndex(idx);
            ApplyApiProviderPreset(g_apiProvider, true);
            SetWindowTextA(st->model, g_apiModel.c_str());
            SetWindowTextA(st->url, g_apiUrl.c_str());
            return 0;
        }
        if(id == API_SAVE && st) {
            int idx = (int)SendMessageA(st->provider,CB_GETCURSEL,0,0);
            g_apiProvider = ProviderFromIndex(idx);
            g_apiKey = TrimString(GetWindowTextString(st->key));
            g_apiModel = TrimString(GetWindowTextString(st->model));
            g_apiUrl = TrimString(GetWindowTextString(st->url));
            if(g_apiKey.empty() || g_apiModel.empty() || g_apiUrl.empty()) {
                MessageBoxA(h,"Add API key, model, and URL before using API mode.","API settings",MB_ICONWARNING|MB_OK);
                return 0;
            }
            g_onlineMode = true;
            SaveApiConfig();
            st->useApi = true;
            DestroyWindow(h);
            return 0;
        }
        if(id == API_LOCAL && st) {
            g_onlineMode = false;
            SaveApiConfig();
            st->useApi = false;
            DestroyWindow(h);
            return 0;
        }
        if(id == API_CANCEL && st) {
            DestroyWindow(h);
            return 0;
        }
        break;
    }
    case WM_CLOSE:
        DestroyWindow(h);
        return 0;
    }
    return DefWindowProcA(h,m,w,l);
}

static bool ShowApiSettingsDialog(HWND parent) {
    static bool registered = false;
    if(!registered) {
        WNDCLASSA wc{};
        wc.lpfnWndProc = ApiDialogProc;
        wc.hInstance = GetModuleHandle(NULL);
        wc.lpszClassName = "LdragoApiSettings";
        wc.hCursor = LoadCursor(NULL,IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
        RegisterClassA(&wc);
        registered = true;
    }
    ApiDialogState st;
    RECT pr{}; GetWindowRect(parent,&pr);
    int ww=480, hh=300;
    int x=pr.left + ((pr.right-pr.left)-ww)/2;
    int y=pr.top + ((pr.bottom-pr.top)-hh)/2;
    HWND dlg = CreateWindowExA(WS_EX_DLGMODALFRAME,"LdragoApiSettings","Online API Settings",
        WS_POPUP|WS_CAPTION|WS_SYSMENU,x,y,ww,hh,parent,NULL,GetModuleHandle(NULL),&st);
    if(!dlg) return false;
    EnableWindow(parent,FALSE);
    ShowWindow(dlg,SW_SHOW);
    UpdateWindow(dlg);
    MSG msg{};
    while(IsWindow(dlg) && GetMessage(&msg,NULL,0,0)) {
        if(!IsDialogMessageA(dlg,&msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    EnableWindow(parent,TRUE);
    SetForegroundWindow(parent);
    return st.useApi;
}

static void Chat_UserBubble(const std::string& text) {
    AppendChatTranscript("\n  You\n  " + text + "\n\n");
    RE_Append(g_chat,"\n",CT_MAIN,false,4);
    RE_Append(g_chat,"  You\n",CA_BLUE,true,11);
    RE_Append(g_chat,("  "+text+"\n").c_str(),CT_MAIN,false,14);
    RE_Append(g_chat,"\n",CT_MAIN,false,4);
    RE_ScrollBot(g_chat);
    SaveMemory();
}

static void Chat_BeginAIBubble() {
    if(!g_twLabelPrinted) {
        AppendChatTranscript("\n  LdragoAI\n");
        RE_Append(g_chat,"\n",CT_MAIN,false,4);
        RE_Append(g_chat,"  LdragoAI\n",CA_PURP,true,11);
        g_twLabelPrinted = true;
    }
}

static void Chat_EndAIBubble() {
    AppendChatTranscript("\n\n");
    RE_Append(g_chat,"\n\n",CT_MAIN,false,4);
    RE_ScrollBot(g_chat);
    g_twLabelPrinted = false;
    SaveMemory();
}

static void Chat_SysLine(const std::string& line) {
    std::string savedLine;
    auto sw=[&](const char* p){return line.rfind(p,0)==0;};
    if(sw("[System]")||sw("[sys]")) {
        savedLine = "  [sys]" + line.substr(line.find(']')+1) + "\n";
        RE_Append(g_chat,savedLine.c_str(),CT_DIMMER,false,11);
    } else if(sw("[Step ")) {
        size_t rb=line.find(']');
        std::string tag=rb!=std::string::npos?line.substr(0,rb+1):"";
        std::string rest=rb!=std::string::npos?line.substr(rb+1):line;
        savedLine = "  " + tag + rest + "\n";
        RE_Append(g_chat,("  "+tag).c_str(),CA_PURP,true,11);
        RE_Append(g_chat,(rest+"\n").c_str(),CT_DIM,false,12);
    } else if(sw("[Error]")||sw("[error]")) {
        savedLine = "  [!] " + line + "\n";
        RE_Append(g_chat,savedLine.c_str(),CA_RED,false,13);
    } else if(line.find("System Ready")!=std::string::npos||
              line.find("Agentic System Ready")!=std::string::npos) {
        savedLine = "\n  [ok] " + line + "\n\n";
        RE_Append(g_chat,"\n",CT_MAIN,false,4);
        RE_Append(g_chat,("  [ok] "+line+"\n").c_str(),CA_GREEN,true,13);
        RE_Append(g_chat,"\n",CT_MAIN,false,4);
    } else if(sw("[Mode]")||sw("[TurboQuant")||sw("[Open]")||sw("[Browser")||
              sw("[Live ")||sw("[Auto")||sw("[TASK")||sw("[Created")||
              sw("[Step 3")||sw("[Step 4")||sw("[Step 5")) {
        savedLine = "  " + line + "\n";
        RE_Append(g_chat,savedLine.c_str(),CT_DIMMER,false,11);
    } else {
        savedLine = "  " + line + "\n";
        RE_Append(g_chat,savedLine.c_str(),CT_DIM,false,13);
    }
    AppendChatTranscript(savedLine);
    RE_ScrollBot(g_chat);
    SaveMemory();
}

// ── Typewriter tick ───────────────────────────────────────────────────────────
static void TW_Tick() {
    if(!g_twActive||g_twPos>=g_twTarget.size()) {
        g_twActive=false;
        KillTimer(g_wnd,TID_TYPE);
        Chat_EndAIBubble();
        return;
    }
    std::string chunk;
    for(int i=0;i<3&&g_twPos<g_twTarget.size();i++,g_twPos++)
        chunk+=g_twTarget[g_twPos];
    AppendChatTranscript(chunk);
    GETTEXTLENGTHEX gtl={GTL_DEFAULT,CP_ACP};
    LRESULT len=SendMessageA(g_chat,EM_GETTEXTLENGTHEX,(WPARAM)&gtl,0);
    SendMessageA(g_chat,EM_SETSEL,len,len);
    CHARFORMAT2A cf={};
    cf.cbSize=sizeof(cf); cf.dwMask=CFM_COLOR|CFM_SIZE|CFM_FACE;
    cf.crTextColor=CT_MAIN; cf.yHeight=14*20;
    strcpy_s(cf.szFaceName,"Segoe UI");
    SendMessageA(g_chat,EM_SETCHARFORMAT,SCF_SELECTION,(LPARAM)&cf);
    SendMessageA(g_chat,EM_REPLACESEL,FALSE,(LPARAM)chunk.c_str());
    RE_ScrollBot(g_chat);
}

static void TW_Queue(const std::string& text) {
    Chat_BeginAIBubble();
    if(!g_twActive) {
        g_twTarget = "  "+text;
        g_twPos    = 0;
        g_twActive = true;
        SetTimer(g_wnd,TID_TYPE,18,NULL);
    } else {
        g_twTarget += " "+text;
    }
}

// ── Code panel line colorizer ─────────────────────────────────────────────────
static void Code_AppendLine(const std::string& line) {
    auto sw=[&](const char* p){return line.rfind(p,0)==0;};
    bool isCmt = sw("//")||sw("#")||sw("/*");
    bool isKw  = line.find("void ")!=std::string::npos||
                 line.find("int ")!=std::string::npos||
                 line.find("def ")!=std::string::npos||
                 line.find("class ")!=std::string::npos||
                 line.find("import ")!=std::string::npos||
                 line.find("return ")!=std::string::npos||
                 line.find("function ")!=std::string::npos;
    COLORREF c = isCmt?CK_CMT:(isKw?CK_KW:CK_STR);
    RE_AppendMono(g_code,(line+"\n").c_str(),c);
    RE_ScrollBot(g_code);
}

static std::vector<std::string> WrapDocumentLine(const std::string& line, size_t width) {
    std::vector<std::string> out;
    std::string remaining = line;
    while(remaining.size() > width) {
        size_t cut = remaining.rfind(' ', width);
        if(cut == std::string::npos || cut < 24) cut = width;
        out.push_back(remaining.substr(0, cut));
        remaining.erase(0, cut);
        while(!remaining.empty() && remaining.front() == ' ') remaining.erase(remaining.begin());
    }
    out.push_back(remaining);
    return out;
}

static void AppendDocumentPage(int pageNo, const std::vector<std::string>& lines) {
    const std::string top = "  +------------------------------------------------------------------+\n";
    RE_AppendMono(g_code, "\n", CT_DIM);
    RE_AppendMono(g_code, top.c_str(), CT_DIM);
    RE_AppendMono(g_code, ("  |                              Page " + std::to_string(pageNo) + "                              |\n").c_str(), CA_BLUE);
    RE_AppendMono(g_code, top.c_str(), CT_DIM);
    for(const auto& line : lines) {
        std::string row = "  |  " + line;
        if(row.size() < 69) row += std::string(69 - row.size(), ' ');
        row += "|\n";
        RE_AppendMono(g_code, row.c_str(), CT_MAIN);
    }
    RE_AppendMono(g_code, top.c_str(), CT_DIM);
}

static void LoadDocumentPreview(const ChatFileEntry& f, const std::string& content) {
    RE_Clear(g_code);
    RE_AppendMono(g_code, ("  " + f.label + "\n").c_str(), CA_GREEN);
    RE_AppendMono(g_code, "  Scroll pages below. Use Save to choose where to save this document.\n", CT_DIM);

    std::vector<std::string> pageLines;
    int pageNo = 1;
    const size_t wrapWidth = 60;
    const size_t linesPerPage = 28;
    std::istringstream ss(content.empty() ? std::string("No document preview content available.") : content);
    std::string line;
    while(std::getline(ss, line)) {
        if(line == "---" || line == "===PAGE===" || line == "[[PAGE_BREAK]]") {
            AppendDocumentPage(pageNo++, pageLines);
            pageLines.clear();
            continue;
        }
        auto wrapped = WrapDocumentLine(line, wrapWidth);
        for(const auto& wrappedLine : wrapped) {
            pageLines.push_back(wrappedLine);
            if(pageLines.size() >= linesPerPage) {
                AppendDocumentPage(pageNo++, pageLines);
                pageLines.clear();
            }
        }
    }
    if(!pageLines.empty() || pageNo == 1) AppendDocumentPage(pageNo, pageLines);
    SendMessage(g_code, EM_SETSEL, 0, 0);
    SendMessage(g_code, EM_SCROLLCARET, 0, 0);
}

static void LoadCodePreview(int chatIdx, int fileIdx) {
    EnsureChatVectors();
    RE_Clear(g_code);
    g_selFile = fileIdx;

    if(chatIdx >= 0 && chatIdx < (int)g_chatFiles.size() &&
       fileIdx >= 0 && fileIdx < (int)g_chatFiles[chatIdx].size()) {
        const ChatFileEntry& f = g_chatFiles[chatIdx][fileIdx];
        if(!f.path.empty() && fs::exists(f.path)) {
            std::ifstream in(f.path);
            std::ostringstream content;
            content << in.rdbuf();
            if(IsDocumentFile(f.label)) {
                LoadDocumentPreview(f, content.str());
                return;
            }
            std::istringstream ss(content.str());
            std::string line;
            while(std::getline(ss,line)) Code_AppendLine(line);
            return;
        }
        if(!f.preview.empty()) {
            if(IsDocumentFile(f.label)) {
                LoadDocumentPreview(f, f.preview);
                return;
            }
            std::istringstream ss(f.preview);
            std::string line;
            while(std::getline(ss,line)) Code_AppendLine(line);
            return;
        }
        RE_AppendMono(g_code,("// No preview available for: " + f.label + "\n").c_str(),CT_DIM);
        return;
    }

    if(chatIdx >= 0 && chatIdx < (int)g_chatCodeContents.size() && !g_chatCodeContents[chatIdx].empty()) {
        std::istringstream ss(g_chatCodeContents[chatIdx]);
        std::string line;
        while(std::getline(ss,line)) Code_AppendLine(line);
        return;
    }

    if(chatIdx >= 0 && chatIdx < (int)g_chatList.size()) {
        fs::path found = FindFirstMatchingFile(g_chatList[chatIdx]);
        if(!found.empty() && fs::exists(found)) {
            AddChatFile(chatIdx, found.filename().string(), found);
            g_selFile = (int)g_chatFiles[chatIdx].size() - 1;
            std::ifstream in(found);
            std::string line;
            while(std::getline(in,line)) Code_AppendLine(line);
            return;
        }
        RE_AppendMono(g_code,("// No matching file found for: " + g_chatList[chatIdx] + "\n").c_str(),CT_DIM);
    }
}

// ── String helpers ────────────────────────────────────────────────────────────

static std::string NormalizeSpacedWords(const std::string &s);
static std::string RemoveInterLetterSpaces(const std::string &s);

static std::string ToLower(const std::string& s) {
    std::string out = s;
    for (auto& c : out) c = (char)tolower((unsigned char)c);
    return out;
}

static std::string CollapseTagSpaces(const std::string &s) {
    std::string out;
    bool in_tag = false;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '<') { in_tag = true; out += c; continue; }
        if (c == '>') { in_tag = false; out += c; continue; }
        if (in_tag) { if (c != ' ') out += c; }
        else { out += c; }
    }
    return out;
}

// ── FIX-D: Check if a line is a "create:/content:" agent command line ─────────
// Returns true if the line should be silently routed to the code panel / discarded
// from the chat typewriter queue, regardless of what else is on it.
static bool IsAgentCommandLine(const std::string& lower_line) {
    auto has_command_token = [&](const char* token) {
        size_t pos = 0;
        while ((pos = lower_line.find(token, pos)) != std::string::npos) {
            const bool left_ok = pos == 0 ||
                lower_line[pos - 1] == ' ' ||
                lower_line[pos - 1] == '\t' ||
                lower_line[pos - 1] == '\n' ||
                lower_line[pos - 1] == '\r' ||
                lower_line[pos - 1] == '.' ||
                lower_line[pos - 1] == ')' ||
                lower_line[pos - 1] == ']';
            if (left_ok) return true;
            pos += strlen(token);
        }
        return false;
    };

    if (has_command_token("create:")) return true;
    if (has_command_token("content:")) return true;
    return false;
}

// ── FIX-C: Lines to silently suppress (internal chatter from main.cpp) ────────
static bool IsSuppressedLine(const std::string& line) {
    // "Agent: " printed by main.cpp before typewriter output — not user content
    if (line == "Agent:" || line == "Agent: ") return true;
    // Trailing typewriter artifacts
    if (line.find("As LdragodestructorAI") != std::string::npos &&
        line.find("created") == std::string::npos) return true;
    return false;
}

// ── Process one incoming line from agent ─────────────────────────────────────
static bool IsCodeLine(const std::string& l) {
    std::string lo=l; for(auto& c:lo)c=(char)tolower((unsigned char)c);
    return lo.find("#include")!=std::string::npos||
           lo.find("void ")!=std::string::npos||
           lo.find("def ")!=std::string::npos||
           lo.find("```")!=std::string::npos||
           lo.find("<!doctype")!=std::string::npos||
           lo.find("<html")!=std::string::npos||
           lo.find("function ")!=std::string::npos||
           lo.find("const ")!=std::string::npos||
           lo.find("class ")!=std::string::npos;
}

static void ProcessLine(const std::string& raw) {
    std::string line; for(char c:raw)if(c!='\r')line+=c;
    if(line.empty())return;

    // ── FIX-A: Handle [[FILE:name]] tag emitted by main.cpp ──────────────────
    if (line.rfind("[[FILE:", 0) == 0 && line.size() > 7) {
        size_t end = line.find("]]", 7);
        if (end != std::string::npos) {
            g_pendingFileName = line.substr(7, end - 7);
        }
        return; // consume silently
    }

    // ── FIX-C: Suppress internal chatter ────────────────────────────────────
    if (IsSuppressedLine(line)) return;

    if(line == "[[CODE_START]]"){
        g_inCodeBlock = true;
        g_activeCodeBlock.clear();
        if(!g_codeOpen){
            g_codeOpen=true; ShowWindow(g_code,SW_SHOW);
            RECT rc; GetClientRect(g_wnd,&rc);
            PostMessage(g_wnd,WM_SIZE,0,MAKELPARAM(rc.right,rc.bottom));
        }
        RE_Clear(g_code);
        return;
    }
    if(line == "[[CODE_END]]"){
        g_inCodeBlock = false;
        if (g_selChat >= 0 && g_selChat < (int)g_chatCodeContents.size()) {
            const std::string& buf = g_activeCodeBlock;
            if (!buf.empty()) {
                if (!g_pendingFileName.empty()) {
                    std::string fname = g_pendingFileName;
                    fs::path resolved = FindFirstMatchingFile(fname);
                    AddChatFile(g_selChat, fname, resolved, buf);

                    g_selFile = FindChatFileIndex(g_selChat, fname);
                    if (g_selFile < 0) g_selFile = 0;
                    if(g_selChat < (int)g_chatExpanded.size()) g_chatExpanded[g_selChat] = true;
                    InvalidateRect(g_wnd,NULL,FALSE);
                }
                g_pendingFileName.clear();
            }
        }
        g_activeCodeBlock.clear();
        return;
    }
    if(g_inCodeBlock){
        Code_AppendLine(line);
        g_activeCodeBlock += line + "\n";
        if(g_selChat>=0 && g_selChat<(int)g_chatCodeContents.size())
            g_chatCodeContents[g_selChat] += line + "\n";
        SaveMemory();
        return;
    }

    // ── Normalize spaced-out model output ────────────────────────────────────
    std::string compact = RemoveInterLetterSpaces(line);
    std::string norm = NormalizeSpacedWords(compact);
    std::string lower_line = ToLower(norm);

    // ── FIX-D: Intercept any create:/content: line BEFORE other checks ───────
    // This prevents the raw agent command from ever reaching TW_Queue.
    if (!g_agentMode && IsAgentCommandLine(lower_line)) {
        // In chat mode, route to code panel; extract filenames from create: pattern
        size_t content_pos = lower_line.find("content:");
        size_t create_pos  = lower_line.find("create:");

        // Extract filenames using the dedicated parser (more reliable than regex on fused text)
        auto create_fns = ExtractCreateFilenames(norm);
        auto regex_fns  = ExtractFilenameCandidates(norm);

        // Merge, prefer create_fns
        std::vector<std::string> all_fns = create_fns;
        for (const auto& f : regex_fns) {
            bool dup = false;
            for (const auto& cf : all_fns) {
                if (fs::path(cf).filename() == fs::path(f).filename()) { dup=true; break; }
            }
            if (!dup) all_fns.push_back(f);
        }

        // Extract the code part (everything after "content:")
        std::string code_part;
        if (content_pos != std::string::npos) {
            size_t colon = norm.find(':', content_pos);
            if (colon != std::string::npos && colon+1 < norm.size()) {
                code_part = norm.substr(colon+1);
                code_part = CollapseTagSpaces(code_part);
            }
        } else if (create_pos != std::string::npos) {
            // create: without content: — treat the whole rest as filenames to register
            // (no actual code to display)
            code_part.clear();
        }

        // Show code in panel if we have something
        if (!code_part.empty()) {
            if(!g_codeOpen) {
                g_codeOpen=true; ShowWindow(g_code,SW_SHOW);
                RECT rc; GetClientRect(g_wnd,&rc);
                PostMessage(g_wnd,WM_SIZE,0,MAKELPARAM(rc.right,rc.bottom));
            }
            RE_Clear(g_code);
            std::istringstream ss(code_part);
            std::string l;
            while(std::getline(ss,l)) Code_AppendLine(l);
            if(g_selChat>=0 && g_selChat<(int)g_chatCodeContents.size())
                g_chatCodeContents[g_selChat] += code_part + "\n";
            SaveMemory();
        }

        // Register file entries in the sidebar
        if (!all_fns.empty()) {
            for (size_t i=0; i<all_fns.size(); ++i) {
                fs::path found = FindFirstMatchingFile(all_fns[i]);
                AddChatFile(g_selChat, all_fns[i], found, i==0 ? code_part : std::string());
            }
        } else if (!code_part.empty() && !g_pendingFileName.empty()) {
            AddChatFile(g_selChat, g_pendingFileName, fs::path(), code_part);
        }
        g_pendingFileName.clear();

        if(g_selChat>=0 && g_selChat<(int)g_chatExpanded.size())
            g_chatExpanded[g_selChat] = true;
        g_selFile = (g_selChat>=0 && g_selChat<(int)g_chatFiles.size() &&
                     !g_chatFiles[g_selChat].empty()) ? 0 : -1;
        InvalidateRect(g_wnd,NULL,FALSE);
        return; // ← CRITICAL: never reaches TW_Queue
    }

    // ── In agent mode: also suppress create: lines from chat display ──────────
    if (g_agentMode && IsAgentCommandLine(lower_line)) {
        return; // agent mode handles file creation in main.cpp; don't echo to chat
    }

    auto sw=[&](const char* p){return line.rfind(p,0)==0;};
    bool isSys = sw("[System]")||sw("[sys]")||sw("[Step ")||sw("[Error]")||
                 sw("[Mode]")||sw("[TurboQuant")||sw("[Open]")||sw("[Browser")||
                 sw("[Live ")||sw("[Auto")||sw("[TASK")||sw("[Created")||
                 sw("[Agent")||sw("[Step 3")||sw("[Step 4")||sw("[Step 5");
    bool isReady = line.find("System Ready")!=std::string::npos||
                   line.find("Agentic System Ready")!=std::string::npos;

    // ── [[CODE_START]] / [[CODE_END]] block handler ───────────────────────────
    if(line == "[[CODE_START]]"){
        g_inCodeBlock = true;
        g_activeCodeBlock.clear();
        if(!g_codeOpen){
            g_codeOpen=true; ShowWindow(g_code,SW_SHOW);
            RECT rc; GetClientRect(g_wnd,&rc);
            PostMessage(g_wnd,WM_SIZE,0,MAKELPARAM(rc.right,rc.bottom));
        }
        RE_Clear(g_code);
        return;
    }
    if(line == "[[CODE_END]]"){
        g_inCodeBlock = false;
        // ── FIX-A: Register the completed code block with a proper filename ──
        if (g_selChat >= 0 && g_selChat < (int)g_chatCodeContents.size()) {
            const std::string& buf = g_activeCodeBlock;
            if (!buf.empty()) {
                // Use pending filename from [[FILE:]] tag if available
                if (g_pendingFileName.empty()) {
                    g_activeCodeBlock.clear();
                    return;
                }
                std::string fname = g_pendingFileName;
                g_pendingFileName.clear();

                // Try to resolve filename on disk
                fs::path resolved = FindFirstMatchingFile(fname);

                // Only add / update — don't duplicate
                bool found_entry = false;
                if (g_selChat < (int)g_chatFiles.size()) {
                    for (auto& f : g_chatFiles[g_selChat]) {
                        if (f.label == fs::path(fname).filename().string()) {
                            if (!resolved.empty()) f.path = resolved;
                            f.preview = buf;
                            found_entry = true;
                            break;
                        }
                    }
                }
                if (!found_entry) {
                    AddChatFile(g_selChat, fname, resolved, buf);
                }
                g_selFile = FindChatFileIndex(g_selChat, fname);
                if (g_selFile < 0) g_selFile = 0;
                if(g_selChat < (int)g_chatExpanded.size()) g_chatExpanded[g_selChat] = true;
                InvalidateRect(g_wnd,NULL,FALSE);
            }
        }
        g_activeCodeBlock.clear();
        return;
    }
    if(g_inCodeBlock){
        Code_AppendLine(line);
        g_activeCodeBlock += line + "\n";
        if(g_selChat>=0 && g_selChat<(int)g_chatCodeContents.size())
            g_chatCodeContents[g_selChat] += line + "\n";
        SaveMemory();
        return;
    }

    if(isSys||isReady) {
        if(g_twActive){
            KillTimer(g_wnd,TID_TYPE);
            g_twActive=false;
            if(g_twPos<g_twTarget.size()) {
                std::string rest = g_twTarget.substr(g_twPos);
                AppendChatTranscript(rest + "\n");
                RE_Append(g_chat,(rest+"\n").c_str(),CT_MAIN,false,14);
            }
            Chat_EndAIBubble();
        }
        Chat_SysLine(line);
        return;
    }

    if(IsCodeLine(line)) {
        if(!g_codeOpen) {
            g_codeOpen=true;
            ShowWindow(g_code,SW_SHOW);
            RECT rc; GetClientRect(g_wnd,&rc);
            PostMessage(g_wnd,WM_SIZE,0,MAKELPARAM(rc.right,rc.bottom));
        }
        Code_AppendLine(line);
        if(g_selChat >= 0 && g_selChat < (int)g_chatCodeContents.size()) {
            g_chatCodeContents[g_selChat] += line + "\n";
            if(!g_pendingFileName.empty()) {
                AddChatFile(g_selChat, g_pendingFileName, fs::path(), g_chatCodeContents[g_selChat]);
            }
            SaveMemory();
        }
        return;
    }

    TW_Queue(line);
}

// ── FIX-B: Child process I/O with proper line accumulation ───────────────────
static void ReadThread(HWND hwnd) {
    CHAR buf[512]; DWORD rd=0;
    while(true) {
        if(!ReadFile(g_hout,buf,sizeof(buf)-1,&rd,NULL)||rd==0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(40));
            if(!g_pi.hProcess) break;
            DWORD code=0;
            if(GetExitCodeProcess(g_pi.hProcess,&code)&&code!=STILL_ACTIVE) break;
            continue;
        }
        buf[rd]='\0';

        // Append to accumulator and extract complete lines
        {
            std::lock_guard<std::mutex> lk(g_mtx);
            g_lineBuf.append(buf, rd);

            // Split on \n, keeping incomplete tail in g_lineBuf
            size_t start = 0;
            while (true) {
                size_t nl = g_lineBuf.find('\n', start);
                if (nl == std::string::npos) break;
                std::string line = g_lineBuf.substr(start, nl - start);
                // Strip \r
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (!line.empty()) g_q.push_back(line);
                start = nl + 1;
            }
            g_lineBuf = g_lineBuf.substr(start); // keep leftover
        }
        PostMessage(hwnd,WM_GOT_LINE,0,0);
    }

    // Flush any remaining buffered content
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        if (!g_lineBuf.empty()) {
            if (!g_lineBuf.empty() && g_lineBuf.back()=='\r')
                g_lineBuf.pop_back();
            if (!g_lineBuf.empty()) g_q.push_back(g_lineBuf);
            g_lineBuf.clear();
        }
    }
    PostMessage(hwnd,WM_GOT_LINE,0,0);
}

static bool LaunchChild(const char* cmd) {
    SECURITY_ATTRIBUTES sa={sizeof(sa),NULL,TRUE};
    HANDLE hOW=0,hIR=0;
    if(!CreatePipe(&g_hout,&hOW,&sa,0))return false;
    SetHandleInformation(g_hout,HANDLE_FLAG_INHERIT,0);
    if(!CreatePipe(&hIR,&g_hin,&sa,0))return false;
    SetHandleInformation(g_hin,HANDLE_FLAG_INHERIT,0);
    STARTUPINFOA si={}; si.cb=sizeof(si);
    si.hStdError=hOW; si.hStdOutput=hOW; si.hStdInput=hIR;
    si.dwFlags|=STARTF_USESTDHANDLES;
    ZeroMemory(&g_pi,sizeof(g_pi));
    BOOL ok=CreateProcessA(NULL,(LPSTR)cmd,NULL,NULL,TRUE,
                           CREATE_NO_WINDOW,NULL,NULL,&si,&g_pi);
    CloseHandle(hOW); CloseHandle(hIR);
    return ok==TRUE;
}

static std::string BuildAgentCommand() {
    std::string cmd = QuoteCommandArg(AgentExePath().string()) + " ";
    cmd += g_agentMode ? "--mode=agent" : "--mode=chat";
    cmd += g_onlineMode ? " --backend=online" : " --backend=local";
    if(!g_onlineMode && !g_localModelPath.empty()) {
        cmd += " --model ";
        cmd += QuoteCommandArg(ResolveLocalModelPathForLaunch());
    }
    return cmd;
}

static std::string BuildServerCommand() {
    std::string cmd = BuildAgentCommand();
    cmd += " --server --port ";
    cmd += std::to_string(SERVER_PORT);
    return cmd;
}

static std::string ServerLocalUrl() {
    return "http://localhost:" + std::to_string(SERVER_PORT) + "/";
}

static std::string ServerLanHintUrl() {
    char name[MAX_COMPUTERNAME_LENGTH + 1]{};
    DWORD size = MAX_COMPUTERNAME_LENGTH + 1;
    if(GetComputerNameA(name, &size) && size > 0) {
        return "http://" + std::string(name, size) + ":" + std::to_string(SERVER_PORT) + "/";
    }
    return "http://<your-computer-ip>:" + std::to_string(SERVER_PORT) + "/";
}

static bool LaunchServerProcess() {
    if(g_serverPi.hProcess) return true;
    std::string cmd = BuildServerCommand();
    STARTUPINFOA si={};
    si.cb=sizeof(si);
    ZeroMemory(&g_serverPi,sizeof(g_serverPi));
    BOOL ok=CreateProcessA(NULL,(LPSTR)cmd.c_str(),NULL,NULL,FALSE,
                           CREATE_NO_WINDOW,NULL,NULL,&si,&g_serverPi);
    g_serverRunning = ok==TRUE;
    return g_serverRunning;
}

static void StopServerProcess() {
    if(g_serverPi.hProcess) {
        TerminateProcess(g_serverPi.hProcess,0);
        CloseHandle(g_serverPi.hProcess);
        CloseHandle(g_serverPi.hThread);
        ZeroMemory(&g_serverPi,sizeof(g_serverPi));
    }
    g_serverRunning = false;
}

static void SendToChild(const std::string& s) {
    if(!g_hin)return;
    std::string out=s+"\n"; DWORD w=0;
    WriteFile(g_hin,out.c_str(),(DWORD)out.size(),&w,NULL);
}

// ── Layout ────────────────────────────────────────────────────────────────────
static void DoLayout(int W,int H) {
    int cW = g_codeOpen?CodePanelWidthForWindow(W):0;
    if(g_codeOpen) g_codePanelW = cW;
    int chatX = SB_W+INSET;
    int chatW = W-SB_W-cW-INSET*2;
    int chatH = H-TB_H-IB_H;

    MoveWindow(g_chat, chatX, TB_H, chatW, chatH, TRUE);

    int iy=H-IB_H+10, iw=chatW-72, ih=IB_H-20;
    MoveWindow(g_inp,  chatX,     iy, iw,  ih, TRUE);
    MoveWindow(g_send, chatX+iw+8,iy, 60,  ih, TRUE);

    if(g_codeOpen) {
        int cx=W-cW;
        MoveWindow(g_code, cx+6, TB_H+CODE_HEAD_H+6, cW-12, H-TB_H-CODE_HEAD_H-12, TRUE);
        MoveWindow(g_bSaveFile, W-CODE_SAVE_W-12, TB_H+8, CODE_SAVE_W, 24, TRUE);
        ShowWindow(g_bSaveFile, SW_SHOW);
    } else if(g_bSaveFile) {
        ShowWindow(g_bSaveFile, SW_HIDE);
    }

    MoveWindow(g_bNew,   8, 12,  SB_W-16, 28, TRUE);
    MoveWindow(g_bMode,  8, 46,  SB_W-16, 26, TRUE);
    MoveWindow(g_bTheme, 8, 78,  SB_W-16, 26, TRUE);
    MoveWindow(g_bCode,  8, 110, SB_W-16, 26, TRUE);
    MoveWindow(g_bDelete,8, 142, SB_W-16, 26, TRUE);
    MoveWindow(g_bBackend,8, 174, SB_W-16, 26, TRUE);
    MoveWindow(g_bServer,8, 206, SB_W-16, 26, TRUE);
}

// ── Draw helpers ──────────────────────────────────────────────────────────────
static void RoundFill(HDC dc,RECT r,int rx,COLORREF fill,COLORREF stroke) {
    HBRUSH hb=CreateSolidBrush(fill);
    HPEN   hp=CreatePen(PS_SOLID,1,stroke);
    SelectObject(dc,hb); SelectObject(dc,hp);
    RoundRect(dc,r.left,r.top,r.right,r.bottom,rx,rx);
    DeleteObject(hb); DeleteObject(hp);
}

static void DrawSidebar(HDC dc,int W,int H) {
    EnsureChatVectors();
    RECT sr={0,0,SB_W,H};
    FillRect(dc,&sr,g_brSide);
    HPEN hp=CreatePen(PS_SOLID,1,CB_BORDER);
    HPEN op=(HPEN)SelectObject(dc,hp);
    MoveToEx(dc,SB_W-1,0,NULL); LineTo(dc,SB_W-1,H);
    SelectObject(dc,op); DeleteObject(hp);
    SetBkMode(dc,TRANSPARENT);
    SelectObject(dc,g_fTitle);
    SetTextColor(dc,CT_MAIN);
    if(g_hLogo) DrawIconEx(dc,14,13,g_hLogo,20,20,0,NULL,DI_NORMAL);
    RECT lr={42,14,SB_W-8,38};
    DrawTextA(dc,"LdragoAI",-1,&lr,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    SelectObject(dc,g_fUI);
    SetTextColor(dc,CT_DIMMER);
    RECT rr={14,244,SB_W-8,260};
    DrawTextA(dc,"RECENT",-1,&rr,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    int y=SIDE_LIST_Y;
    for(int i=0;i<(int)g_chatList.size();i++){
        RECT er={6,y,SB_W-6,y+30};
        if(i==g_selChat){RoundFill(dc,er,7,CB_HOVER,CB_BORDER);SetTextColor(dc,CT_MAIN);}
        else SetTextColor(dc,CT_DIM);
        RECT tr={18,y,SB_W-10,y+30};
        std::string label = g_chatList[i];
        DrawTextA(dc,label.c_str(),-1,&tr,
                  DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        y += SIDE_CHAT_H;
    }
}

static void DrawTopBar(HDC dc,int W) {
    RECT tr={SB_W,0,W,TB_H};
    FillRect(dc,&tr,g_brMain);
    HPEN hp=CreatePen(PS_SOLID,1,CB_BORDER);
    HPEN op=(HPEN)SelectObject(dc,hp);
    MoveToEx(dc,SB_W,TB_H-1,NULL); LineTo(dc,W,TB_H-1);
    SelectObject(dc,op); DeleteObject(hp);
    SetBkMode(dc,TRANSPARENT);
    SelectObject(dc,g_fTitle);
    SetTextColor(dc,CT_MAIN);
    if(g_hLogo) DrawIconEx(dc,SB_W+14,13,g_hLogo,20,20,0,NULL,DI_NORMAL);
    RECT nr={SB_W+42,0,SB_W+360,TB_H};
    DrawTextA(dc,"Ldrago",-1,&nr,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    if(g_codeOpen){
        SelectObject(dc,g_fUI);
        SetTextColor(dc,CA_BLUE);
        RECT cr={W-180,0,W-10,TB_H};
        DrawTextA(dc,"[ code panel ]",-1,&cr,DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
    }
}

static void DrawInputArea(HDC dc,int W,int H) {
    int cW=g_codeOpen?CodePanelWidthForWindow(W):0;
    RECT br={SB_W,H-IB_H,W-cW,H};
    FillRect(dc,&br,g_brMain);
    HPEN hp=CreatePen(PS_SOLID,1,CB_BORDER);
    HPEN op=(HPEN)SelectObject(dc,hp);
    MoveToEx(dc,SB_W,H-IB_H,NULL); LineTo(dc,W-cW,H-IB_H);
    SelectObject(dc,op); DeleteObject(hp);
    int chatX=SB_W+INSET;
    int chatW=W-SB_W-cW-INSET*2;
    RECT ir={chatX-2,H-IB_H+8,chatX+chatW-72+2,H-8};
    RoundFill(dc,ir,10,CB_INPUT,CB_BORDERL);
}

static void DrawCodePanel(HDC dc,int W,int H) {
    if(!g_codeOpen)return;
    EnsureChatVectors();
    int cW=CodePanelWidthForWindow(W);
    int cx=W-cW;
    RECT cr={cx,TB_H,W,H};
    FillRect(dc,&cr,g_brCode);
    HPEN hp=CreatePen(PS_SOLID,1,CB_BORDER);
    HPEN op=(HPEN)SelectObject(dc,hp);
    MoveToEx(dc,cx,TB_H,NULL); LineTo(dc,cx,H);
    SelectObject(dc,op); DeleteObject(hp);
    RECT sr=CodeSplitterRect(W,H);
    HBRUSH splitBrush=CreateSolidBrush(CB_SURF);
    FillRect(dc,&sr,splitBrush);
    DeleteObject(splitBrush);
    hp=CreatePen(PS_SOLID,1,CB_BORDERL); op=(HPEN)SelectObject(dc,hp);
    int sx=(sr.left+sr.right)/2;
    MoveToEx(dc,sx,TB_H+12,NULL); LineTo(dc,sx,H-12);
    SelectObject(dc,op); DeleteObject(hp);
    SetBkMode(dc,TRANSPARENT); SelectObject(dc,g_fUI); SetTextColor(dc,CT_DIMMER);
    RECT lr={cx+10,TB_H,cx+cW-10,TB_H+18};
    DrawTextA(dc,"Files",-1,&lr,DT_LEFT|DT_VCENTER|DT_SINGLELINE);

    int x = cx + 10;
    int chipY = TB_H + 38;
    const int chipGap = 6;
    const int rowGap = 6;
    const int chipH = 18;
    const int maxChipRight = W - 10;
    const int maxChipBottom = TB_H + CODE_HEAD_H - 8;
    bool drewChip = false;
    if(g_selChat >= 0 && g_selChat < (int)g_chatFiles.size()) {
        for(int i=0; i<(int)g_chatFiles[g_selChat].size(); ++i) {
            int chipW = 54 + (int)g_chatFiles[g_selChat][i].label.size() * 7;
            if(chipW > 132) chipW = 132;
            if(x + chipW > maxChipRight) {
                x = cx + 10;
                chipY += chipH + rowGap;
            }
            if(chipY + chipH > maxChipBottom) break;
            RECT chip={x,chipY,x+chipW,chipY+chipH};
            bool sel = i == g_selFile;
            RoundFill(dc,chip,6,sel?CB_HOVER:CB_SURF,sel?CA_BLUE:CB_BORDER);
            SetTextColor(dc,sel?CT_MAIN:CT_DIM);
            RECT ct={x+7,chipY,x+chipW-7,chipY+chipH};
            DrawTextA(dc,g_chatFiles[g_selChat][i].label.c_str(),-1,&ct,
                      DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            x += chipW + chipGap;
            drewChip = true;
        }
    }
    if(!drewChip) {
        SetTextColor(dc,CT_DIMMER);
        RECT empty={cx+48,TB_H+38,W-10,TB_H+56};
        DrawTextA(dc,"No files",-1,&empty,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    }
    hp=CreatePen(PS_SOLID,1,CB_BORDER); op=(HPEN)SelectObject(dc,hp);
    MoveToEx(dc,cx,TB_H+CODE_HEAD_H,NULL); LineTo(dc,W,TB_H+CODE_HEAD_H);
    SelectObject(dc,op); DeleteObject(hp);
}

// ── Owner-draw sidebar button ─────────────────────────────────────────────────
static void DrawSideBtn(DRAWITEMSTRUCT* d, const char* label, COLORREF txc) {
    bool press=(d->itemState&ODS_SELECTED)!=0;
    COLORREF bg=press?CB_BORDER:CB_SIDE;
    RoundFill(d->hDC,d->rcItem,7,bg,CB_BORDER);
    SetTextColor(d->hDC,txc);
    SetBkMode(d->hDC,TRANSPARENT);
    SelectObject(d->hDC,g_fUI);
    DrawTextA(d->hDC,label,-1,&d->rcItem,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}

// ── Input subclass: Enter=send, Shift+Enter=newline ───────────────────────────
static WNDPROC g_origInp=0;
static LRESULT CALLBACK InpProc(HWND h,UINT m,WPARAM w,LPARAM l) {
    if(m==WM_KEYDOWN&&w==VK_RETURN&&!(GetKeyState(VK_SHIFT)&0x8000)){
        SendMessage(GetParent(h),WM_COMMAND,MAKEWPARAM(ID_SEND,BN_CLICKED),(LPARAM)g_send);
        return 0;
    }
    return CallWindowProc(g_origInp,h,m,w,l);
}

// ── Restart child with new mode ───────────────────────────────────────────────
static void RestartChild() {
    if(g_pi.hProcess){
        if(g_hin){CloseHandle(g_hin);g_hin=0;}
        if(g_hout){CloseHandle(g_hout);g_hout=0;}
        TerminateProcess(g_pi.hProcess,0);
        CloseHandle(g_pi.hProcess); CloseHandle(g_pi.hThread);
        ZeroMemory(&g_pi,sizeof(g_pi));
    }
    std::string cmd = BuildAgentCommand();
    if(LaunchChild(cmd.c_str())){
        RE_Append(g_chat,"  [sys] Agent restarted\n",CT_DIMMER,false,11);
        std::thread(ReadThread,g_wnd).detach();
    } else {
        RE_Append(g_chat,"  [!] Relaunch failed\n",CA_RED,false,13);
    }
}

// ── WndProc ───────────────────────────────────────────────────────────────────
static LRESULT CALLBACK WndProc(HWND hw,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg){

    case WM_CREATE:{
        g_wnd = (HWND)hw;
        LoadLibraryA("Msftedit.dll");
        if(!GetModuleHandleA("Msftedit.dll"))LoadLibraryA("Riched20.dll");

        auto MkFont=[](int h,int wt,const char* face)->HFONT{
            return CreateFontA(h,0,0,0,wt,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,
                               h==13?(FIXED_PITCH|FF_MODERN):(VARIABLE_PITCH|FF_SWISS),face);};
        g_fUI    = MkFont(13,FW_NORMAL,"Segoe UI");
        g_fChat  = MkFont(14,FW_NORMAL,"Segoe UI");
        g_fMono  = MkFont(13,FW_NORMAL,"Consolas");
        g_fTitle = MkFont(15,FW_SEMIBOLD,"Segoe UI Semibold");
        g_fSemi  = MkFont(13,FW_SEMIBOLD,"Segoe UI Semibold");

        SetDarkPalette(); RebuildBrushes();
        LoadMemory();
        LoadApiConfig();

        const char* re=GetModuleHandleA("Msftedit.dll")?"RichEdit50W":"RICHEDIT20A";
        g_chat=CreateWindowExA(0,re,"",
            WS_CHILD|WS_VISIBLE|WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY,
            0,0,0,0,hw,(HMENU)(UINT_PTR)ID_CHAT,GetModuleHandle(NULL),NULL);
        SendMessage(g_chat,WM_SETFONT,(WPARAM)g_fChat,TRUE);
        SendMessageA(g_chat,EM_SETBKGNDCOLOR,0,(LPARAM)CB_MAIN);
        {LONG e=GetWindowLong(g_chat,GWL_EXSTYLE);
         SetWindowLong(g_chat,GWL_EXSTYLE,e&~WS_EX_CLIENTEDGE);
         SetWindowPos(g_chat,0,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);}
        SendMessageA(g_chat,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELONG(8,8));

        g_code=CreateWindowExA(0,re,"",
            WS_CHILD|WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY,
            0,0,0,0,hw,(HMENU)(UINT_PTR)ID_CODE,GetModuleHandle(NULL),NULL);
        SendMessage(g_code,WM_SETFONT,(WPARAM)g_fMono,TRUE);
        SendMessageA(g_code,EM_SETBKGNDCOLOR,0,(LPARAM)CB_CODE);
        {LONG e=GetWindowLong(g_code,GWL_EXSTYLE);
         SetWindowLong(g_code,GWL_EXSTYLE,e&~WS_EX_CLIENTEDGE);
         SetWindowPos(g_code,0,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);}
        SendMessageA(g_code,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELONG(8,8));
        ShowWindow(g_code,SW_HIDE);

        g_inp=CreateWindowExA(0,"EDIT","",
            WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,
            0,0,0,0,hw,(HMENU)(UINT_PTR)ID_INPUT,GetModuleHandle(NULL),NULL);
        SendMessage(g_inp,WM_SETFONT,(WPARAM)g_fChat,TRUE);
        {LONG e=GetWindowLong(g_inp,GWL_EXSTYLE);
         SetWindowLong(g_inp,GWL_EXSTYLE,e&~WS_EX_CLIENTEDGE);
         SetWindowPos(g_inp,0,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);}

        g_send=CreateWindowA("BUTTON","Send",
            WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,
            0,0,0,0,hw,(HMENU)(UINT_PTR)ID_SEND,GetModuleHandle(NULL),NULL);
        SendMessage(g_send,WM_SETFONT,(WPARAM)g_fUI,TRUE);

        g_bSaveFile=CreateWindowA("BUTTON","Save",
            WS_CHILD|BS_OWNERDRAW,
            0,0,0,0,hw,(HMENU)(UINT_PTR)ID_SAVEFILE,GetModuleHandle(NULL),NULL);
        SendMessage(g_bSaveFile,WM_SETFONT,(WPARAM)g_fUI,TRUE);

        auto MkSB=[&](int id,const char* lbl)->HWND{
            return CreateWindowA("BUTTON",lbl,
                WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,
                0,0,0,0,hw,(HMENU)(UINT_PTR)id,GetModuleHandle(NULL),NULL);};
        g_bNew   = MkSB(ID_NEW,   "+ New chat");
        g_bMode  = MkSB(ID_MODE,  g_agentMode?"Agent Mode":"Chat Mode");
        g_bTheme = MkSB(ID_THEME, "Light Mode");
        g_bCode  = MkSB(ID_CODEPAN,"Code Panel");
        g_bDelete = MkSB(ID_DELETE,"Delete Chat");
        g_bBackend = MkSB(ID_BACKEND,g_onlineMode?"Online API":"Local AI");
        g_bServer = MkSB(ID_SERVER,"Start Server");
        for(auto b:{g_bNew,g_bMode,g_bTheme,g_bCode,g_bDelete,g_bBackend,g_bServer})
            SendMessage(b,WM_SETFONT,(WPARAM)g_fUI,TRUE);

        g_origInp=(WNDPROC)SetWindowLongPtr(g_inp,GWLP_WNDPROC,(LONG_PTR)InpProc);

        RE_Append(g_chat,"\n",CT_MAIN,false,6);
        RE_Append(g_chat,"  Welcome to Ldrago\n",CT_MAIN,true,18);
        RE_Append(g_chat,"  Agentic quantitative intelligence system\n\n",CT_DIM,false,13);

        std::string cmd = BuildAgentCommand();
        if(LaunchChild(cmd.c_str())){
            RE_Append(g_chat,"  [sys] Launched my_agent.exe\n",CT_DIMMER,false,11);
            std::thread(ReadThread,hw).detach();
        } else {
            RE_Append(g_chat,"  [!]  Failed to launch my_agent.exe -- check working directory\n",CA_RED,false,13);
        }
        break;
    }

    case WM_GOT_LINE:{
        std::lock_guard<std::mutex> lk(g_mtx);
        for(const auto& s:g_q) ProcessLine(s);
        g_q.clear();
        break;
    }

    case WM_TIMER:
        if(wp==TID_TYPE) TW_Tick();
        break;

    case WM_COMMAND:{
        int id=LOWORD(wp);
        if(id==ID_SEND){
            char buf[2048]={};
            GetWindowTextA(g_inp,buf,sizeof(buf));
            std::string line(buf);
            if(!line.empty()){
                EnsureActiveChatForMessage(line);
                Chat_UserBubble(line);
                SendToChild(line);
                SetWindowTextA(g_inp,"");
                SetFocus(g_inp);
                InvalidateRect(hw,NULL,FALSE);
            }
        }
        if(id==ID_NEW){
            RE_Clear(g_chat); RE_Clear(g_code);
            RE_Append(g_chat,"\n  New conversation started.\n\n",CT_DIM,false,13);
            StartChatWithTitle("New chat");
            g_pendingFileName.clear();
            InvalidateRect(hw,NULL,FALSE);
        }
        if(id==ID_MODE){
            g_agentMode=!g_agentMode;
            SetWindowTextA(g_bMode,g_agentMode?"Agent Mode":"Chat Mode");
            RE_Append(g_chat,("  [sys] Switched to "+(std::string)(g_agentMode?"Agent":"Chat")+" mode\n").c_str(),CT_DIMMER,false,11);
            RestartChild();
            InvalidateRect(hw,NULL,FALSE);
        }
        if(id==ID_THEME){
            g_lightMode=!g_lightMode;
            if(g_lightMode){SetLightPalette();SetWindowTextA(g_bTheme,"Dark Mode");}
            else           {SetDarkPalette(); SetWindowTextA(g_bTheme,"Light Mode");}
            RebuildBrushes();
            InvalidateRect(hw,NULL,TRUE);
        }
        if(id==ID_CODEPAN){
            g_codeOpen=!g_codeOpen;
            ShowWindow(g_code,g_codeOpen?SW_SHOW:SW_HIDE);
            RECT rc; GetClientRect(hw,&rc);
            SendMessage(hw,WM_SIZE,0,MAKELPARAM(rc.right,rc.bottom));
        }
        if(id==ID_DELETE){
            DeleteSelectedChat();
            InvalidateRect(hw,NULL,FALSE);
        }
        if(id==ID_BACKEND){
            bool wasOnline = g_onlineMode;
            bool changed = false;
            bool useApi = false;
            if(g_onlineMode) {
                useApi = ShowApiSettingsDialog(hw);
                changed = useApi || wasOnline != g_onlineMode;
            } else {
                int localResult = ShowLocalModelDialog(hw);
                if(localResult == 2) {
                    useApi = ShowApiSettingsDialog(hw);
                    changed = useApi || wasOnline != g_onlineMode;
                } else {
                    changed = localResult == 1;
                }
            }
            SetWindowTextA(g_bBackend,g_onlineMode?"Online API":"Local AI");
            if(changed) {
                RE_Append(g_chat,("  [sys] Switched to "+(std::string)(g_onlineMode?"Online API":"Local AI")+" backend\n").c_str(),CT_DIMMER,false,11);
                if(!g_onlineMode) {
                    RE_Append(g_chat,("  [sys] Local model: " + g_localModelPath + "\n").c_str(),CT_DIMMER,false,11);
                }
                RestartChild();
            }
            InvalidateRect(hw,NULL,FALSE);
        }
        if(id==ID_SERVER){
            if(g_serverRunning) {
                StopServerProcess();
                SetWindowTextA(g_bServer,"Start Server");
                RE_Append(g_chat,"  [server] Stopped browser server\n",CT_DIMMER,false,11);
            } else if(LaunchServerProcess()) {
                std::string localUrl = ServerLocalUrl();
                std::string lanUrl = ServerLanHintUrl();
                SetWindowTextA(g_bServer,"Stop Server");
                RE_Append(g_chat,("  [server] Running: " + localUrl + "\n").c_str(),CA_GREEN,false,11);
                RE_Append(g_chat,("  [server] Same Wi-Fi/hotspot: " + lanUrl + "\n").c_str(),CT_DIM,false,11);
                ShellExecuteA(hw,"open",localUrl.c_str(),NULL,NULL,SW_SHOWNORMAL);
            } else {
                RE_Append(g_chat,"  [!] Server launch failed\n",CA_RED,false,13);
            }
            RE_ScrollBot(g_chat);
            InvalidateRect(hw,NULL,FALSE);
        }
        if(id==ID_SAVEFILE){
            std::string savedPath, error;
            if(SaveSelectedCodeFile(savedPath,error)) {
                RE_Append(g_chat,("  [saved] " + savedPath + "\n").c_str(),CA_GREEN,false,11);
                AppendChatTranscript("  [saved] " + savedPath + "\n");
            } else if(!error.empty()) {
                RE_Append(g_chat,("  [!] Save failed: " + error + "\n").c_str(),CA_RED,false,11);
                AppendChatTranscript("  [!] Save failed: " + error + "\n");
            }
            RE_ScrollBot(g_chat);
            InvalidateRect(hw,NULL,FALSE);
        }
        break;
    }

    case WM_SIZE:
        DoLayout(LOWORD(lp),HIWORD(lp));
        InvalidateRect(hw,NULL,FALSE);
        break;

    case WM_SETCURSOR:{
        if(g_codeOpen && LOWORD(lp) == HTCLIENT) {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hw,&pt);
            RECT rc; GetClientRect(hw,&rc);
            RECT sr = CodeSplitterRect(rc.right,rc.bottom);
            if(PtInRect(&sr,pt)) {
                SetCursor(LoadCursor(NULL,IDC_SIZEWE));
                return TRUE;
            }
        }
        break;
    }

    case WM_PAINT:{
        PAINTSTRUCT ps; HDC dc=BeginPaint(hw,&ps);
        RECT rc; GetClientRect(hw,&rc);
        FillRect(dc,&rc,g_brMain);
        DrawSidebar(dc,rc.right,rc.bottom);
        DrawTopBar(dc,rc.right);
        DrawInputArea(dc,rc.right,rc.bottom);
        DrawCodePanel(dc,rc.right,rc.bottom);
        EndPaint(hw,&ps);
        break;
    }

    case WM_ERASEBKGND: return 1;

    case WM_CTLCOLOREDIT:{
        HDC dc=(HDC)wp; HWND ctl=(HWND)lp;
        SetBkMode(dc,TRANSPARENT);
        if(ctl==g_inp){SetBkColor(dc,CB_INPUT);SetTextColor(dc,CT_MAIN);return(LRESULT)g_brInput;}
        if(ctl==g_chat){SetBkColor(dc,CB_MAIN);SetTextColor(dc,CT_MAIN);return(LRESULT)g_brMain;}
        if(ctl==g_code){SetBkColor(dc,CB_CODE);SetTextColor(dc,CT_MAIN);return(LRESULT)g_brCode;}
        return(LRESULT)g_brMain;
    }
    case WM_CTLCOLORSTATIC:{
        HDC dc=(HDC)wp;
        SetBkMode(dc,TRANSPARENT); SetTextColor(dc,CT_DIM);
        return(LRESULT)g_brMain;
    }

    case WM_DRAWITEM:{
        auto* d=(DRAWITEMSTRUCT*)lp;
        if(d->CtlID==ID_SEND){
            bool pr=(d->itemState&ODS_SELECTED)!=0;
            RoundFill(d->hDC,d->rcItem,8,pr?CA_PURP:CA_BLUE,pr?CA_PURP:CA_BLUE);
            SetTextColor(d->hDC,RGB(255,255,255));
            SetBkMode(d->hDC,TRANSPARENT);
            SelectObject(d->hDC,g_fSemi);
            DrawTextA(d->hDC,"Send",-1,&d->rcItem,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            return TRUE;
        }
        if(d->CtlID==ID_SAVEFILE){
            bool pr=(d->itemState&ODS_SELECTED)!=0;
            RoundFill(d->hDC,d->rcItem,7,pr?CA_GREEN:CB_SURF,pr?CA_GREEN:CB_BORDERL);
            SetTextColor(d->hDC,pr?RGB(255,255,255):CA_GREEN);
            SetBkMode(d->hDC,TRANSPARENT);
            SelectObject(d->hDC,g_fSemi);
            DrawTextA(d->hDC,"Save",-1,&d->rcItem,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            return TRUE;
        }
        if(d->CtlID==ID_NEW)    {DrawSideBtn(d,"+ New chat",CT_MAIN);return TRUE;}
        if(d->CtlID==ID_MODE)   {DrawSideBtn(d,g_agentMode?"* Agent":"o Chat",
                                              g_agentMode?CA_BLUE:CT_DIM);return TRUE;}
        if(d->CtlID==ID_THEME)  {DrawSideBtn(d,g_lightMode?"* Dark":"~ Light",CT_DIM);return TRUE;}
        if(d->CtlID==ID_CODEPAN){DrawSideBtn(d,"{ } Code",g_codeOpen?CA_BLUE:CT_DIM);return TRUE;}
        if(d->CtlID==ID_DELETE) {DrawSideBtn(d,"- Delete",g_selChat>=0?CA_RED:CT_DIMMER);return TRUE;}
        if(d->CtlID==ID_BACKEND){DrawSideBtn(d,g_onlineMode?"@ API":"# Local",g_onlineMode?CA_GREEN:CT_DIM);return TRUE;}
        if(d->CtlID==ID_SERVER) {DrawSideBtn(d,g_serverRunning?"Stop Server":"Start Server",g_serverRunning?CA_GREEN:CT_DIM);return TRUE;}
        break;
    }

    case WM_LBUTTONDOWN:{
        int mx=GET_X_LPARAM(lp),my=GET_Y_LPARAM(lp);
        EnsureChatVectors();
        RECT rc; GetClientRect(hw,&rc);
        if(g_codeOpen) {
            RECT sr = CodeSplitterRect(rc.right,rc.bottom);
            POINT pt{mx,my};
            if(PtInRect(&sr,pt)) {
                g_draggingCodeSplit = true;
                SetCapture(hw);
                SetCursor(LoadCursor(NULL,IDC_SIZEWE));
                return 0;
            }
        }
        if(g_codeOpen && mx >= rc.right-CodePanelWidthForWindow(rc.right) && my >= TB_H && my < TB_H+CODE_HEAD_H){
            int cW=CodePanelWidthForWindow(rc.right);
            int cx=rc.right-cW;
            int x=cx+10;
            int chipY=TB_H+38;
            const int chipGap = 6;
            const int rowGap = 6;
            const int chipH = 18;
            const int maxChipRight = rc.right - 10;
            const int maxChipBottom = TB_H + CODE_HEAD_H - 8;
            if(g_selChat >= 0 && g_selChat < (int)g_chatFiles.size()) {
                for(int i=0; i<(int)g_chatFiles[g_selChat].size(); ++i) {
                    int chipW = 54 + (int)g_chatFiles[g_selChat][i].label.size() * 7;
                    if(chipW > 132) chipW = 132;
                    if(x + chipW > maxChipRight) {
                        x = cx + 10;
                        chipY += chipH + rowGap;
                    }
                    if(chipY + chipH > maxChipBottom) break;
                    RECT chip={x,chipY,x+chipW,chipY+chipH};
                    if(mx>=chip.left && mx<chip.right && my>=chip.top && my<chip.bottom) {
                        LoadCodePreview(g_selChat,i);
                        InvalidateRect(hw,NULL,FALSE);
                        return 0;
                    }
                    x += chipW + chipGap;
                }
            }
        }
        if(mx<SB_W&&my>=SIDE_LIST_Y){
            int y=SIDE_LIST_Y;
            for(int idx=0; idx<(int)g_chatList.size(); ++idx){
                if(my>=y && my<y+SIDE_CHAT_H){
                    g_selChat=idx;
                    g_selFile = -1;
                    g_codeOpen = true;
                    ShowWindow(g_code,SW_SHOW);
                    PostMessage(hw,WM_SIZE,0,MAKELPARAM(rc.right,rc.bottom));
                    RenderChatTranscript(idx);
                    LoadCodePreview(idx);
                    InvalidateRect(hw,NULL,FALSE);
                    return 0;
                }
                y += SIDE_CHAT_H;
            }
        }
        break;
    }

    case WM_MOUSEMOVE:{
        if(g_draggingCodeSplit) {
            RECT rc; GetClientRect(hw,&rc);
            int mx=GET_X_LPARAM(lp);
            g_codePanelW = BoundCodePanelWidth(rc.right, rc.right - mx);
            DoLayout(rc.right,rc.bottom);
            InvalidateRect(hw,NULL,FALSE);
            SetCursor(LoadCursor(NULL,IDC_SIZEWE));
            return 0;
        }
        if(g_codeOpen) {
            RECT rc; GetClientRect(hw,&rc);
            POINT pt{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
            RECT sr = CodeSplitterRect(rc.right,rc.bottom);
            if(PtInRect(&sr,pt)) SetCursor(LoadCursor(NULL,IDC_SIZEWE));
        }
        break;
    }

    case WM_LBUTTONUP:
        if(g_draggingCodeSplit) {
            g_draggingCodeSplit = false;
            ReleaseCapture();
            RECT rc; GetClientRect(hw,&rc);
            DoLayout(rc.right,rc.bottom);
            InvalidateRect(hw,NULL,FALSE);
            return 0;
        }
        break;

    case WM_CAPTURECHANGED:
        g_draggingCodeSplit = false;
        break;

    case WM_DESTROY:{
        SaveMemory();
        KillTimer(hw,TID_TYPE);
        if(g_hin)CloseHandle(g_hin);
        if(g_hout)CloseHandle(g_hout);
        if(g_pi.hProcess){TerminateProcess(g_pi.hProcess,0);
            CloseHandle(g_pi.hProcess);CloseHandle(g_pi.hThread);}
        StopServerProcess();
        DeleteObject(g_fUI);DeleteObject(g_fChat);
        DeleteObject(g_fMono);DeleteObject(g_fTitle);DeleteObject(g_fSemi);
        DeleteObject(g_brMain);DeleteObject(g_brSide);
        DeleteObject(g_brInput);DeleteObject(g_brCode);
        PostQuitMessage(0); break;
    }
    default: return DefWindowProc(hw,msg,wp,lp);
    }
    return 0;
}

// ── WinMain ───────────────────────────────────────────────────────────────────
int APIENTRY WinMain(HINSTANCE hI,HINSTANCE,LPSTR,int nShow){
    InitCommonControls();
    SetProcessDPIAware();

    const char CLS[]="LdragoGUI3";
    g_hLogo=LoadIcon(hI,MAKEINTRESOURCE(IDI_LDRAGO));
    WNDCLASSA wc={};
    wc.lpfnWndProc=WndProc; wc.hInstance=hI;
    wc.lpszClassName=CLS;
    wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    wc.hIcon=g_hLogo;
    wc.hbrBackground=NULL;
    RegisterClassA(&wc);

    g_wnd=CreateWindowExA(0,CLS,"Ldrago",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,CW_USEDEFAULT,1020,700,
        NULL,NULL,hI,NULL);
    if(!g_wnd)return 0;
    if(g_hLogo) {
        SendMessage(g_wnd,WM_SETICON,ICON_BIG,(LPARAM)g_hLogo);
        SendMessage(g_wnd,WM_SETICON,ICON_SMALL,(LPARAM)g_hLogo);
    }

    BOOL dark=TRUE;
    DwmSetWindowAttribute(g_wnd,20,&dark,sizeof(dark));

    RECT rc; GetClientRect(g_wnd,&rc);
    DoLayout(rc.right,rc.bottom);

    ShowWindow(g_wnd,nShow);
    UpdateWindow(g_wnd);
    SetFocus(g_inp);

    MSG msg={};
    while(GetMessage(&msg,NULL,0,0)){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

// ── String normalization helpers (defined after WinMain to avoid forward-decl issues) ──
static std::string NormalizeSpacedWords(const std::string &s) {
    std::string out = s;
    try {
        std::regex re("((?:[A-Za-z]\\s){2,}[A-Za-z])");
        std::smatch m;
        int limit = 20;
        while (limit-- > 0 && std::regex_search(out, m, re)) {
            std::string grp = m.str(1);
            std::string collapsed;
            for (char c : grp) if (c != ' ') collapsed += c;
            out = m.prefix().str() + collapsed + m.suffix().str();
        }
    } catch (...) {}
    return out;
}

static std::string RemoveInterLetterSpaces(const std::string &s) {
    std::string cur = s;
    try {
        // FIX: also handle dot as a valid "bridge" character so
        // "p o r t f o l i o . h t m l" collapses to "portfolio.html"
        // We run two passes: one for alpha/digit/underscore, one that
        // also bridges through a single dot.
        std::regex r1("([A-Za-z0-9_])\\s+([A-Za-z0-9_])");
        std::string nxt;
        bool changed = true;
        int limit = 30;
        while (changed && limit-- > 0) {
            nxt = std::regex_replace(cur, r1, "$1$2");
            changed = (nxt != cur);
            cur = nxt;
        }
        // Second pass: collapse "word . ext" → "word.ext"
        std::regex r2("([A-Za-z0-9_])\\s*\\.\\s*([A-Za-z])");
        changed = true; limit = 10;
        while (changed && limit-- > 0) {
            nxt = std::regex_replace(cur, r2, "$1.$2");
            changed = (nxt != cur);
            cur = nxt;
        }
    } catch (...) {}
    return cur;
}
