// Opens a verify-only AES provider and creates a SHA-256 hash on it; returns the failing call's result, or the hash's.
extern "C" __declspec(dllimport) int __stdcall CryptAcquireContextW(unsigned long long* phProv, const wchar_t* szContainer, const wchar_t* szProvider, unsigned long dwProvType, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptCreateHash(unsigned long long hProv, unsigned int Algid, unsigned long long hKey, unsigned long dwFlags, unsigned long long* phHash);

struct Sha256_0000000140BB4140
{
    unsigned long long hProv;
    unsigned long long hHash;
};

// 0x0000000140BB4140
int sub_0000000140BB4140(Sha256_0000000140BB4140* pThis)
{
    int nResult = CryptAcquireContextW(&pThis->hProv, 0, 0, 24, 0xF0000040);
    if (nResult)
    {
        nResult = CryptCreateHash(pThis->hProv, 0x800C, 0, 0, &pThis->hHash);
    }
    return nResult;
}
