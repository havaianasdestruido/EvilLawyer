#include <windows.h>
#include <string>
#include "resource.h" // Ensure IDR_MY_TEXT is defined here

inline bool ExtractResourceToTemp(int resourceId, LPCWSTR resourceType, const std::wstring& outputFileName) {
    // 1. Locate and load the resource from the current executable
    HRSRC hRes = FindResourceW(nullptr, MAKEINTRESOURCEW(resourceId), resourceType);
    if (!hRes) return false;

    HGLOBAL hResData = LoadResource(nullptr, hRes);
    if (!hResData) return false;

    DWORD resSize = SizeofResource(nullptr, hRes);
    void* pResData = LockResource(hResData);
    if (!pResData || resSize == 0) return false;

    // 2. Resolve the %TEMP% directory path
    wchar_t tempDir[MAX_PATH];
    DWORD pathLen = GetTempPathW(MAX_PATH, tempDir);
    if (pathLen == 0 || pathLen > MAX_PATH) return false;

    std::wstring fullOutputPath = std::wstring(tempDir) + outputFileName;

    // 3. Create the file in %TEMP% and write the raw resource bytes
    HANDLE hFile = CreateFileW(
        fullOutputPath.c_str(),
        GENERIC_WRITE,
        0,
        nullptr,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        nullptr
    );

    if (hFile == INVALID_HANDLE_VALUE) return false;

    DWORD bytesWritten = 0;
    BOOL writeSuccess = WriteFile(hFile, pResData, resSize, &bytesWritten, nullptr);
    CloseHandle(hFile);

    return writeSuccess && (bytesWritten == resSize);
}


inline int License() {
    if (ExtractResourceToTemp(IDR_TXT1, L"TXT", L"LICENSE.txt")) {
        return 0;
    }
    return 1;
}
