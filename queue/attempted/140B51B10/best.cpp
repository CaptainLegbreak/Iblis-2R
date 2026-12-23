#include <string.h>
#include <emmintrin.h>
extern "C" __declspec(dllimport) unsigned long __stdcall GetEnvironmentVariableW(const wchar_t* szName, wchar_t* pBuffer, unsigned long nSize);
extern "C" __declspec(dllimport) int __stdcall SetDllDirectoryW(const wchar_t* szPath);
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t* szName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* szName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hModule);

// The console's texture compressor, loaded from its development kit where that is installed.
struct Xbtc_140B51B10
{
    void* hModule;                          // 0x00
    void* pfnCompress;                      // 0x08
    void* pfnDecompress;                    // 0x10
};
extern void* g_00000001420931F0;   // 0x00000001420931F0

// 0x0000000140B51B10
Xbtc_140B51B10* sub_0000000140B51B10()
{
    Xbtc_140B51B10& tXbtc = reinterpret_cast<Xbtc_140B51B10&>(g_00000001420931F0);
    const wchar_t szVariable[] = { L'G', L'X', L'D', L'K', L'L', L'a', L't', L'e', L's', L't', 0 };
    const wchar_t szLibrary[] = { L'X', L'B', L'T', L'C', L'.', L'd', L'l', L'l', 0 };
    *(__m128i*)&tXbtc = _mm_setzero_si128();
    tXbtc.pfnDecompress = nullptr;
    wchar_t szPath[0x30C];
    unsigned long nLength = GetEnvironmentVariableW(szVariable, szPath, 0x30C);
    if (nLength > 0 && nLength < 0x30C - 13 && szPath[0])
    {
        if (szPath[nLength - 1] != L'\\')
            szPath[nLength++] = L'\\';
        wchar_t* const pEnd = szPath + nLength;
        pEnd[0] = L'b';
        pEnd[1] = L'i';
        pEnd[2] = L'n';
        pEnd[3] = L'\\';
        pEnd[4] = L'S';
        pEnd[5] = L'c';
        pEnd[6] = L'a';
        pEnd[7] = L'r';
        pEnd[8] = L'l';
        pEnd[9] = L'e';
        pEnd[10] = L't';
        pEnd[11] = L't';
        pEnd[12] = 0;
        SetDllDirectoryW(szPath);
        tXbtc.hModule = LoadLibraryW(szLibrary);
        if (tXbtc.hModule)
        {
            tXbtc.pfnCompress = GetProcAddress(tXbtc.hModule, "XBTCCompressStream");
            tXbtc.pfnDecompress = GetProcAddress(tXbtc.hModule, "XBTCDecompressStream");
            if (!tXbtc.pfnCompress || !tXbtc.pfnDecompress)
                FreeLibrary(tXbtc.hModule);
        }
    }
    return &tXbtc;
}
