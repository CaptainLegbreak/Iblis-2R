extern "C" __declspec(dllimport) int __stdcall CryptAcquireContextW(unsigned long long* phProv, const wchar_t* szContainer, const wchar_t* szProvider, unsigned long dwProvType, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptGenRandom(unsigned long long hProv, unsigned long dwLen, unsigned char* pbBuffer);
extern "C" __declspec(dllimport) int __stdcall CryptReleaseContext(unsigned long long hProv, unsigned long dwFlags);

// Fills the buffer with random bytes from a temporary verify-only RSA provider; returns 0, or 2 when the provider or the bytes cannot be had.
// 0x0000000140BAC040
int sub_0000000140BAC040(void* pUnused, unsigned char* pBuffer, unsigned long long nLength)
{
    unsigned long long hProvider = 0;
    if (!CryptAcquireContextW(&hProvider, 0, 0, 1, 0xF0000040))
        return 2;
    if (!CryptGenRandom(hProvider, (unsigned long)nLength, pBuffer))
    {
        CryptReleaseContext(hProvider, 0);
        return 2;
    }
    CryptReleaseContext(hProvider, 0);
    return 0;
}
