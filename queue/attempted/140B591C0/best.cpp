// iblis: std:c++17
#include <string.h>

typedef struct HKEY__* HKEY;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef long LONG;

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, DWORD dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) LONG __stdcall RegOpenKeyExW(HKEY hKey, const wchar_t* lpSubKey, DWORD ulOptions, DWORD samDesired, HKEY* phkResult);
extern "C" __declspec(dllimport) LONG __stdcall RegQueryValueExW(HKEY hKey, const wchar_t* lpValueName, DWORD* lpReserved, DWORD* lpType, BYTE* lpData, DWORD* lpcbData);
extern "C" __declspec(dllimport) LONG __stdcall RegCloseKey(HKEY hKey);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Wide string with 0x80 characters of inline storage.
struct WideBuffer_140B591C0
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aInline[0x80];                      // 0x18

    WideBuffer_140B591C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x80;
        bNotOwned = 1;
    }

    ~WideBuffer_140B591C0()
    {
        if (!bNotOwned)
        {
            wchar_t* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }

    explicit WideBuffer_140B591C0(unsigned long long nLength)
        : WideBuffer_140B591C0()
    {
        if (nLength > nCapacity)
        {
            wchar_t* pNew = (wchar_t*)sub_0000000140B3AC60()->Allocate(nLength * sizeof(wchar_t), 0x10);
            nCapacity = nLength;
            bNotOwned = 0;
            pData = pNew;
        }
        memset(pData, 0, ((pData + nLength) - pData) * sizeof(wchar_t));
        nSize = nLength;
    }
};

// Reads a registry value: the key and value names are UTF-8; *pcbData is set to cbData before the query.
// Returns the Windows error code.
// 0x0000000140B591C0
LONG sub_0000000140B591C0(HKEY hKey, const char* szSubKey, const char* szValueName, void* pUnused, DWORD* pType, BYTE* pData, DWORD cbData, DWORD* pcbData)
{
    wchar_t wszSubKey[260];
    if (!MultiByteToWideChar(0xFDE9, 0, szSubKey, -1, wszSubKey, 260))
        return GetLastError();
    HKEY hSubKey;
    LONG lResult = RegOpenKeyExW(hKey, wszSubKey, 0, 0x20219, &hSubKey);
    if (lResult != 0)
        return lResult;
    long long nLength = MultiByteToWideChar(0xFDE9, 0, szValueName, -1, nullptr, 0);
    if (!nLength)
        lResult = GetLastError();
    else
    {
        WideBuffer_140B591C0 tValueName(nLength);
        MultiByteToWideChar(0xFDE9, 0, szValueName, -1, tValueName.pData, (int)nLength);
        *pcbData = cbData;
        lResult = RegQueryValueExW(hSubKey, tValueName.pData, nullptr, pType, pData, pcbData);
    }
    RegCloseKey(hSubKey);
    return lResult;
}
