#pragma warning(disable : 4996)
#include <Windows.h>


#include <VersionHelpers.h>
#include <cstdio>
#include <winnt.h>

int main() {

    typedef int(WINAPI* messagebox)(HWND hWnd, LPCTSTR lpText, LPCTSTR lpCaption, UINT uType);

    HMODULE hUser32 = LoadLibraryW(L"user32.dll");
    if (!hUser32) {
        printf("LoadLibrary user32.dll failed, err = %lu\n", GetLastError());
    }
    else {
        printf("LoadLibrary user32.dll OK\n");
    }


    const HMODULE hUser32s = GetModuleHandleW(L"User32.dll");
    if (hUser32s)
    {
        printf("come here1\n");

        const auto functionMessageBox = reinterpret_cast<messagebox>(GetProcAddress(hUser32s, "MessageBoxA"));
        if (functionMessageBox) {
            int result = functionMessageBox(
                NULL,                    // hWnd
                TEXT("Hello from DLL"),  // lpText
                TEXT("Test"),            // lpCaption
                MB_OK                    // uType
            );
        }


    }
    DWORD err = GetLastError();
    printf("GetLastError = %lu\n", err);



    return 0;
}

