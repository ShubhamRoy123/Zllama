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
#include <shlobj.h>
#include <shobjidl.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include "setup_resource.h"
#include "resource.h"

void RegisterAppInSettings(std::wstring installPath) {
    HKEY hKey;
    std::wstring registryPath = L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Ldrago";

    // CRITICAL FIX: KEY_WOW64_64KEY flag add kiya hai taaki bypass na ho
    DWORD accessFlags = KEY_WRITE | KEY_WOW64_64KEY; 

    if (RegCreateKeyExW(HKEY_CURRENT_USER, registryPath.c_str(), 0, NULL, 
                        REG_OPTION_NON_VOLATILE, accessFlags, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        
        std::wstring displayName = L"Ldrago";
        std::wstring displayVersion = L"1.0.0";
        std::wstring publisher = L"Shubham Roy";
        
        // Path fix: double backslash ya quotes handle karne ke liye
        std::wstring uninstallString = L"\"" + installPath + L"\\setup_main.exe\" --uninstall"; 
        std::wstring displayIcon = installPath + L"\\setup_main.exe,0"; 

        // Values set karna
        RegSetValueExW(hKey, L"DisplayName", 0, REG_SZ, (BYTE*)displayName.c_str(), (displayName.length() + 1) * sizeof(wchar_t));
        RegSetValueExW(hKey, L"UninstallString", 0, REG_SZ, (BYTE*)uninstallString.c_str(), (uninstallString.length() + 1) * sizeof(wchar_t));
        RegSetValueExW(hKey, L"DisplayIcon", 0, REG_SZ, (BYTE*)displayIcon.c_str(), (displayIcon.length() + 1) * sizeof(wchar_t));
        RegSetValueExW(hKey, L"DisplayVersion", 0, REG_SZ, (BYTE*)displayVersion.c_str(), (displayVersion.length() + 1) * sizeof(wchar_t));
        RegSetValueExW(hKey, L"Publisher", 0, REG_SZ, (BYTE*)publisher.c_str(), (publisher.length() + 1) * sizeof(wchar_t));

        // Windows Refresh notification (Settings app ko batane ke liye ki data update hua hai)
        RegCloseKey(hKey);
        
        // Yeh line Windows explorer aur settings ko force refresh karti hai
        SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL); 
    }
}

static const wchar_t* SETUP_CLASS = L"LdragoSetupWizard";

struct SetupUiState {
    std::wstring installDir;
    bool accepted = false;
    bool canceled = false;
    HWND edit = nullptr;
};

static std::wstring widen(const std::string& s) {
    if(s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),nullptr,0);
    std::wstring out(n,L'\0');
    MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),out.data(),n);
    return out;
}

static std::wstring local_appdata() {
    wchar_t path[MAX_PATH]{};
    if(SUCCEEDED(SHGetFolderPathW(nullptr,CSIDL_LOCAL_APPDATA,nullptr,SHGFP_TYPE_CURRENT,path))) {
        return path;
    }
    wchar_t* env = _wgetenv(L"LOCALAPPDATA");
    return env ? env : L".";
}

static std::wstring desktop_dir() {
    wchar_t path[MAX_PATH]{};
    if(SUCCEEDED(SHGetFolderPathW(nullptr,CSIDL_DESKTOPDIRECTORY,nullptr,SHGFP_TYPE_CURRENT,path))) {
        return path;
    }
    return L"";
}

static LRESULT CALLBACK SetupWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if(m == WM_CLOSE) {
        DestroyWindow(h);
        return 0;
    }
    return DefWindowProcW(h,m,w,l);
}

static void register_setup_class(HINSTANCE hInst) {
    static bool registered = false;
    if(registered) return;
    WNDCLASSW wc{};
    wc.lpfnWndProc = SetupWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = SETUP_CLASS;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(hInst, MAKEINTRESOURCE(IDI_LDRAGO));
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&wc);
    registered = true;
}

static HWND make_control(HWND parent, const wchar_t* cls, const wchar_t* text, DWORD style,
                         int x, int y, int w, int h, int id) {
    HWND c = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style,
        x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(nullptr), nullptr);
    SendMessageW(c, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
    return c;
}

static bool pump_modal(HWND wnd, SetupUiState& st) {
    MSG msg{};
    while(IsWindow(wnd) && GetMessageW(&msg, nullptr, 0, 0)) {
        if(!IsDialogMessageW(wnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if(st.accepted || st.canceled) {
            DestroyWindow(wnd);
            break;
        }
    }
    return st.accepted && !st.canceled;
}

static bool show_license_page(HINSTANCE hInst) {
    register_setup_class(hInst);
    SetupUiState st;
    HWND wnd = CreateWindowExW(WS_EX_DLGMODALFRAME, SETUP_CLASS, L"Ldrago Setup",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 640, 470, nullptr, nullptr, hInst, nullptr);
    if(!wnd) return false;
    SetWindowLongPtrW(wnd, GWLP_USERDATA, (LONG_PTR)&st);

    make_control(wnd, L"STATIC", L"Ldrago Setup License Agreement", 0, 22, 18, 560, 24, 0);
    std::wstring license =
        L"Please read this agreement before installing Ldrago.\r\n\r\n"
        L"\r\n\r\n"
        L"================================================================================\r\n"
        L"STANDARD PROPRIETARY END-USER LICENSE AGREEMENT (EULA)\r\n"
        L"================================================================================\r\n"
        L"LICENSE TYPE: CLOSED SOURCE - PROPRIETARY - NON-DISTRIBUTABLE\r\n"
        L"COPYRIGHT HOLDER: SHUBHAM ROY \r\n"
        L"EFFECTIVE YEAR: 2026 ALL RIGHTS RESERVED\r\n\r\n"
        L"IMPORTANT-READ CAREFULLY: This End-User License Agreement (\"EULA\") is a legal \r\n"
        L"agreement between you (either an individual or a single entity) and the Copyright \r\n"
        L"Holder, SHUBHAM ROY, for the software product accompanying this EULA, which includes \r\n"
        L"computer software, source code, binaries, object code, associated media, printed \r\n"
        L"materials, and \"online\" or electronic documentation (\"Software\").\r\n\r\n"
        L"BY INITIALIZING, DOWNLOADING, COPYING, INSTALLING, OR OTHERWISE USING THE SOFTWARE, \r\n"
        L"YOU AGREE TO BE BOUND BY THE TERMS OF THIS EULA. IF YOU DO NOT AGREE TO THE TERMS \r\n"
        L"OF THIS EULA, DO NOT DOWNLOAD, INSTALL, COPY, OR USE THE SOFTWARE.\r\n\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"1. INTELLECTUAL PROPERTY OWNERSHIP AND COPYRIGHT ASSERTION\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"1.1 Ownership. The Software is protected by national copyright laws, international \r\n"
        L"copyright treaties, and other intellectual property laws and treaties. The Software \r\n"
        L"is licensed, not sold. All title, ownership rights, and intellectual property \r\n"
        L"rights in and to the Software (including but not limited to any source code, \r\n"
        L"algorithms, architecture, visual interfaces, graphics, animations, video, audio, \r\n"
        L"music, text, and applets incorporated into the Software) are exclusively owned \r\n"
        L"by the creator, SHUBHAM ROY.\r\n\r\n"
        L"1.2 Reservation of Rights. All rights not expressly granted to you under this EULA \r\n"
        L"are strictly reserved by SHUBHAM ROY. No implied licenses are granted under any \r\n"
        L"intellectual property rights.\r\n\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"2. RESTRICTIONS ON USE, MODIFICATION, AND DISTRIBUTION\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"2.1 No Copying or Duplication. You may not copy, duplicate, replicate, or \r\n"
        L"reproduce the Software, source code, or documentation, in whole or in part, via \r\n"
        L"any medium, electronic, mechanical, or otherwise, without the prior express \r\n"
        L"written consensus of SHUBHAM ROY.\r\n\r\n"
        L"2.2 No Modification or Derivative Works. You shall not modify, adapt, alter, \r\n"
        L"translate, or create derivative works based upon the Software or any portion of \r\n"
        L"its source code. You shall not merge the Software into any other computer program \r\n"
        L"or code structure.\r\n\r\n"
        L"2.3 Reverse Engineering Prohibited. You strictly agree not to decompile, \r\n"
        L"disassemble, decrypt, extract, or reverse-engineer the source code, core algorithms, \r\n"
        L"or underlying architecture of the Software, nor attempt to bypass any technological \r\n"
        L"measures implemented to protect the code base.\r\n\r\n"
        L"2.4 No Distribution or Sublicensing. You are strictly prohibited from distributing, \r\n"
        L"conveying, publishing, renting, leasing, lending, selling, sublicensing, assigning, \r\n"
        L"or transferring the Software or your rights under this EULA to any third party under \r\n"
        L"any circumstances. Any such unauthorized transfer shall be deemed null and void \r\n"
        L"and constitutes an immediate material breach.\r\n\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"3. CONFIDENTIALITY AND TRADE SECRETS\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"3.1 Confidential Information. You acknowledge that the Software, including its \r\n"
        L"source code structure, organization, layout, and logic, constitutes highly valuable \r\n"
        L"confidential trade secrets belonging exclusively to SHUBHAM ROY. \r\n\r\n"
        L"3.2 Non-Disclosure. You agree to maintain the absolute confidentiality of the \r\n"
        L"source code and shall not disclose, expose, or demonstrate the code structure \r\n"
        L"to any third party without explicit prior written authorization.\r\n\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"4. TERMINATION OF AGREEMENT\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"4.1 Automatic Termination. Without prejudice to any other rights, SHUBHAM ROY \r\n"
        L"may terminate this EULA immediately and automatically if you fail to comply with \r\n"
        L"any terms and conditions stated herein. \r\n\r\n"
        L"4.2 Effect of Termination. Upon termination, you must immediately cease all use \r\n"
        L"of the Software and permanently destroy all copies, binaries, and source files \r\n"
        L"of the Software in your possession, custody, or control.\r\n\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"5. ENFORCEMENT AND REMEDIES FOR INFRINGEMENT\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"5.1 Legal Remedies. Any unauthorized copying, distribution, modification, or \r\n"
        L"exposure of this source code will be prosecuted to the maximum extent permitted \r\n"
        L"by law. SHUBHAM ROY reserves the right to seek emergency injunctive relief, \r\n"
        L"statutory damages, legal fees, and civil or criminal penalties against any \r\n"
        L"individual or entity found in violation of this copyright.\r\n\r\n"
        L"5.2 Jurisdiction. This Agreement shall be governed by, construed, and enforced \r\n"
        L"in accordance with the substantive laws of India, including the Indian Copyright \r\n"
        L"Act, 1957 (Sections 51, 63, and associated provisions), without regard to its \r\n"
        L"conflict of laws principles.\r\n\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"6. DISCLAIMER OF WARRANTY AND LIMITATION OF LIABILITY\r\n"
        L"--------------------------------------------------------------------------------\r\n"
        L"6.1 NO WARRANTY. THE SOFTWARE IS PROVIDED \"AS IS\" WITHOUT WARRANTY OF ANY KIND, \r\n"
        L"EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES \r\n"
        L"OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. THE ENTIRE RISK AS TO \r\n"
        L"THE QUALITY AND PERFORMANCE OF THE SOFTWARE IS WITH YOU.\r\n\r\n"
        L"6.2 LIMITATION OF LIABILITY. IN NO EVENT SHALL THE COPYRIGHT HOLDER, SHUBHAM ROY, \r\n"
        L"BE LIABLE FOR ANY CONSEQUENTIAL, INCIDENTAL, DIRECT, INDIRECT, SPECIAL, PUNITIVE, \r\n"
        L"OR OTHER DAMAGES WHATSOEVER (INCLUDING, WITHOUT LIMITATION, DAMAGES FOR LOSS OF \r\n"
        L"BUSINESS PROFITS, BUSINESS INTERRUPTION, LOSS OF BUSINESS INFORMATION, OR OTHER \r\n"
        L"PECUNIARY LOSS) ARISING OUT OF THIS AGREEMENT OR THE USE OF OR INABILITY TO USE \r\n"
        L"THE SOFTWARE.\r\n"
        L"================================================================================";
        L"Click I Agree to continue.";
    make_control(wnd, L"EDIT", license.c_str(),
        WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL,
        22, 54, 580, 320, 0);
    HWND agree = make_control(wnd, L"BUTTON", L"I Agree", BS_DEFPUSHBUTTON, 394, 394, 98, 30, 1001);
    make_control(wnd, L"BUTTON", L"Cancel", 0, 504, 394, 98, 30, 1002);

    SetWindowLongPtrW(wnd, GWLP_WNDPROC, (LONG_PTR)+[](HWND h, UINT m, WPARAM w, LPARAM l)->LRESULT {
        SetupUiState* st = (SetupUiState*)GetWindowLongPtrW(h, GWLP_USERDATA);
        if(m == WM_COMMAND && st) {
            if(LOWORD(w) == 1001) { st->accepted = true; return 0; }
            if(LOWORD(w) == 1002) { st->canceled = true; return 0; }
        }
        if(m == WM_CLOSE && st) { st->canceled = true; return 0; }
        return SetupWndProc(h,m,w,l);
    });
    ShowWindow(wnd, SW_SHOW);
    SetFocus(agree);
    return pump_modal(wnd, st);
}

static std::wstring browse_folder(HWND owner, const std::wstring& initial) {
    BROWSEINFOW bi{};
    bi.hwndOwner = owner;
    bi.lpszTitle = L"Select where to install Ldrago";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&bi);
    if(!pidl) return L"";
    wchar_t path[MAX_PATH]{};
    SHGetPathFromIDListW(pidl, path);
    CoTaskMemFree(pidl);
    return path;
}

static bool show_install_dir_page(HINSTANCE hInst, std::wstring& installDir) {
    register_setup_class(hInst);
    SetupUiState st;
    st.installDir = installDir;
    HWND wnd = CreateWindowExW(WS_EX_DLGMODALFRAME, SETUP_CLASS, L"Ldrago Setup - Install Location",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 640, 260, nullptr, nullptr, hInst, nullptr);
    if(!wnd) return false;
    SetWindowLongPtrW(wnd, GWLP_USERDATA, (LONG_PTR)&st);

    make_control(wnd, L"STATIC", L"Choose Install Location", 0, 22, 20, 560, 24, 0);
    make_control(wnd, L"STATIC", L"Setup will install Ldrago into this folder.", 0, 22, 52, 560, 20, 0);
    st.edit = make_control(wnd, L"EDIT", installDir.c_str(), WS_BORDER | ES_AUTOHSCROLL, 22, 88, 470, 24, 1101);
    make_control(wnd, L"BUTTON", L"Browse...", 0, 504, 86, 98, 28, 1102);
    make_control(wnd, L"BUTTON", L"Install", BS_DEFPUSHBUTTON, 394, 164, 98, 30, 1103);
    make_control(wnd, L"BUTTON", L"Cancel", 0, 504, 164, 98, 30, 1104);

    SetWindowLongPtrW(wnd, GWLP_WNDPROC, (LONG_PTR)+[](HWND h, UINT m, WPARAM w, LPARAM l)->LRESULT {
        SetupUiState* st = (SetupUiState*)GetWindowLongPtrW(h, GWLP_USERDATA);
        if(m == WM_COMMAND && st) {
            if(LOWORD(w) == 1102) {
                std::wstring chosen = browse_folder(h, st->installDir);
                if(!chosen.empty()) {
                    st->installDir = chosen + L"\\Ldrago";
                    SetWindowTextW(st->edit, st->installDir.c_str());
                }
                return 0;
            }
            if(LOWORD(w) == 1103) {
                wchar_t buf[MAX_PATH * 4]{};
                GetWindowTextW(st->edit, buf, (int)(sizeof(buf)/sizeof(buf[0])));
                st->installDir = buf;
                st->accepted = !st->installDir.empty();
                return 0;
            }
            if(LOWORD(w) == 1104) { st->canceled = true; return 0; }
        }
        if(m == WM_CLOSE && st) { st->canceled = true; return 0; }
        return SetupWndProc(h,m,w,l);
    });
    ShowWindow(wnd, SW_SHOW);
    bool ok = pump_modal(wnd, st);
    if(ok) installDir = st.installDir;
    return ok;
}

struct ProgressUi {
    HWND wnd = nullptr;
    HWND text = nullptr;
    HWND bar = nullptr;
};

static ProgressUi show_progress_page(HINSTANCE hInst) {
    register_setup_class(hInst);
    InitCommonControls();
    ProgressUi ui;
    ui.wnd = CreateWindowExW(WS_EX_DLGMODALFRAME, SETUP_CLASS, L"Ldrago Setup - Installing",
        WS_OVERLAPPED | WS_CAPTION,
        CW_USEDEFAULT, CW_USEDEFAULT, 560, 190, nullptr, nullptr, hInst, nullptr);
    make_control(ui.wnd, L"STATIC", L"Installing Ldrago...", 0, 22, 22, 500, 22, 0);
    ui.text = make_control(ui.wnd, L"STATIC", L"Preparing installation...", 0, 22, 58, 500, 22, 0);
    ui.bar = make_control(ui.wnd, PROGRESS_CLASSW, L"", 0, 22, 92, 500, 24, 0);
    SendMessageW(ui.bar, PBM_SETRANGE, 0, MAKELPARAM(0, 100));
    ShowWindow(ui.wnd, SW_SHOW);
    UpdateWindow(ui.wnd);
    return ui;
}

static void progress_step(ProgressUi& ui, int value, const wchar_t* msg) {
    SetWindowTextW(ui.text, msg);
    SendMessageW(ui.bar, PBM_SETPOS, value, 0);
    UpdateWindow(ui.wnd);
    MSG m{};
    while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
}

static bool ensure_dir(const std::wstring& path) {
    if(CreateDirectoryW(path.c_str(),nullptr) || GetLastError() == ERROR_ALREADY_EXISTS) return true;
    size_t pos = path.find_last_of(L"\\/");
    if(pos != std::wstring::npos) {
        ensure_dir(path.substr(0,pos));
        return CreateDirectoryW(path.c_str(),nullptr) || GetLastError() == ERROR_ALREADY_EXISTS;
    }
    return false;
}

static bool write_resource(int id, const std::wstring& dest, std::wstring& error) {
    HMODULE mod = GetModuleHandleW(nullptr);
    HRSRC res = FindResourceW(mod, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10));
    if(!res) { error = L"Missing setup payload resource."; return false; }
    HGLOBAL handle = LoadResource(mod,res);
    DWORD size = SizeofResource(mod,res);
    void* data = LockResource(handle);
    if(!data || size == 0) { error = L"Could not read setup payload."; return false; }
    size_t slash = dest.find_last_of(L"\\/");
    if(slash != std::wstring::npos) ensure_dir(dest.substr(0,slash));
    HANDLE f = CreateFileW(dest.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(f == INVALID_HANDLE_VALUE) { error = L"Could not write " + dest; return false; }
    DWORD written = 0;
    BOOL ok = WriteFile(f,data,size,&written,nullptr);
    CloseHandle(f);
    if(!ok || written != size) { error = L"Could not finish writing " + dest; return false; }
    return true;
}

static bool write_text(const std::wstring& dest, const std::string& text, std::wstring& error) {
    size_t slash = dest.find_last_of(L"\\/");
    if(slash != std::wstring::npos) ensure_dir(dest.substr(0,slash));
    std::ofstream out(dest, std::ios::binary | std::ios::trunc);
    if(!out) { error = L"Could not write " + dest; return false; }
    out << text;
    return true;
}

static bool create_shortcut(const std::wstring& linkPath, const std::wstring& target,
                            const std::wstring& workingDir, const std::wstring& description,
                            std::wstring& error) {
    HRESULT hr = CoInitialize(nullptr);
    bool initialized = SUCCEEDED(hr);
    IShellLinkW* link = nullptr;
    hr = CoCreateInstance(CLSID_ShellLink,nullptr,CLSCTX_INPROC_SERVER,IID_IShellLinkW,(void**)&link);
    if(FAILED(hr) || !link) {
        error = L"Could not create desktop shortcut.";
        if(initialized) CoUninitialize();
        return false;
    }
    link->SetPath(target.c_str());
    link->SetWorkingDirectory(workingDir.c_str());
    link->SetDescription(description.c_str());
    link->SetIconLocation(target.c_str(),0);

    IPersistFile* file = nullptr;
    hr = link->QueryInterface(IID_IPersistFile,(void**)&file);
    if(SUCCEEDED(hr) && file) {
        hr = file->Save(linkPath.c_str(),TRUE);
        file->Release();
    }
    link->Release();
    if(initialized) CoUninitialize();
    if(FAILED(hr)) {
        error = L"Could not save desktop shortcut.";
        return false;
    }
    return true;
}

static void add_user_path(const std::wstring& dir) {
    DWORD type = REG_EXPAND_SZ;
    wchar_t current[32767]{};
    DWORD bytes = sizeof(current);
    HKEY key = nullptr;
    if(RegOpenKeyExW(HKEY_CURRENT_USER,L"Environment",0,KEY_READ|KEY_WRITE,&key) != ERROR_SUCCESS) return;
    RegQueryValueExW(key,L"Path",nullptr,&type,(LPBYTE)current,&bytes);
    std::wstring path = current;
    std::wstring needle = dir;
    std::wstring lowerPath = path, lowerNeedle = needle;
    CharLowerBuffW(lowerPath.data(),(DWORD)lowerPath.size());
    CharLowerBuffW(lowerNeedle.data(),(DWORD)lowerNeedle.size());
    if(lowerPath.find(lowerNeedle) == std::wstring::npos) {
        if(!path.empty() && path.back() != L';') path += L";";
        path += dir;
        RegSetValueExW(key,L"Path",0,REG_EXPAND_SZ,(const BYTE*)path.c_str(),(DWORD)((path.size()+1)*sizeof(wchar_t)));
        SendMessageTimeoutW(HWND_BROADCAST,WM_SETTINGCHANGE,0,(LPARAM)L"Environment",SMTO_ABORTIFHUNG,3000,nullptr);
    }
    RegCloseKey(key);
}

int APIENTRY WinMain(HINSTANCE hInst,HINSTANCE,LPSTR,int) {
    if(!show_license_page(hInst)) {
        return 0;
    }

    std::wstring install = local_appdata() + L"\\Programs\\Ldrago";
    if(!show_install_dir_page(hInst, install)) {
        return 0;
    }
    ProgressUi progress = show_progress_page(hInst);
    progress_step(progress, 5, L"Creating install folders...");
    std::wstring models = install + L"\\models";
    ensure_dir(install);
    ensure_dir(models);

    std::wstring error;
    struct Item { int id; const wchar_t* name; };
    std::vector<Item> items = {
        {IDR_SETUP_LDRAGO_GUI,L"LdragoGUI.exe"},
        {IDR_SETUP_AGENT,L"my_agent.exe"},
        {IDR_SETUP_GGML,L"ggml.dll"},
        {IDR_SETUP_GGML_BASE,L"ggml-base.dll"},
        {IDR_SETUP_GGML_CPU,L"ggml-cpu.dll"},
        {IDR_SETUP_LLAMA,L"llama.dll"}
    };
    int step = 15;
    for(const auto& item : items) {
        progress_step(progress, step, item.name);
        if(!write_resource(item.id,install + L"\\" + item.name,error)) {
            DestroyWindow(progress.wnd);
            MessageBoxW(nullptr,error.c_str(),L"Ldrago Setup Failed",MB_OK|MB_ICONERROR);
            return 1;
        }
        step += 10;
    }

    progress_step(progress, 78, L"Creating command shortcuts...");
    std::string terminalCmd =
        "@echo off\r\n"
        "pushd \"%~dp0\" >nul\r\n"
        "set \"_ldrago_model=\"\r\n"
        "if exist \"%~dp0models\\phi31.gguf\" set \"_ldrago_model=%~dp0models\\phi31.gguf\"\r\n"
        "if not defined _ldrago_model if exist \"%~dp0models\\phi3.gguf\" set \"_ldrago_model=%~dp0models\\phi3.gguf\"\r\n"
        "for %%F in (\"%~dp0models\\*.gguf\") do (\r\n"
        "    if not defined _ldrago_model set \"_ldrago_model=%%~fF\"\r\n"
        ")\r\n"
        "if defined _ldrago_model (\r\n"
        "    \"%~dp0my_agent.exe\" --model \"%_ldrago_model%\" %*\r\n"
        ") else (\r\n"
        "    \"%~dp0my_agent.exe\" %*\r\n"
        ")\r\n"
        "popd >nul\r\n";

    std::string guiCmd =
        "@echo off\r\n"
        "start \"\" \"%~dp0LdragoGUI.exe\" %*\r\n";

    if(!write_text(install + L"\\Ldrago.cmd",terminalCmd,error) ||
       !write_text(install + L"\\LdragoGUI.cmd",guiCmd,error)) {
        DestroyWindow(progress.wnd);
        MessageBoxW(nullptr,error.c_str(),L"Ldrago Setup Failed",MB_OK|MB_ICONERROR);
        return 1;
    }

    progress_step(progress, 86, L"Creating desktop shortcut...");
    std::wstring desktop = desktop_dir();
    if(!desktop.empty()) {
        create_shortcut(desktop + L"\\Ldrago.lnk", install + L"\\LdragoGUI.exe",
            install, L"Ldrago", error);
    }

    progress_step(progress, 92, L"Updating user PATH...");
    add_user_path(install);
    progress_step(progress, 100, L"Installation complete.");
    Sleep(500);
    DestroyWindow(progress.wnd);

    std::wstring done =
        L"Ldrago installed successfully.\n\n"
        L"Open a new terminal and run:\n"
        L"    Ldrago\n\n"
        L"To open the GUI, run:\n"
        L"    LdragoGUI\n\n"
        L"Install folder:\n" + install;
    MessageBoxW(nullptr,done.c_str(),L"Ldrago Setup Complete",MB_OK|MB_ICONINFORMATION);
    return 0;
}
