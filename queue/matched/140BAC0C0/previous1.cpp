extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) int __stdcall CryptAcquireContextW(unsigned long long* phProv, const wchar_t* szContainer, const wchar_t* szProvider, unsigned long dwProvType, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptCreateHash(unsigned long long hProv, unsigned int Algid, unsigned long long hKey, unsigned long dwFlags, unsigned long long* phHash);
extern "C" __declspec(dllimport) int __stdcall CryptHashData(unsigned long long hHash, const unsigned char* pbData, unsigned long dwDataLen, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptGetHashParam(unsigned long long hHash, unsigned long dwParam, unsigned char* pbData, unsigned long* pdwDataLen, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptDestroyHash(unsigned long long hHash);
extern "C" __declspec(dllimport) int __stdcall CryptReleaseContext(unsigned long long hProv, unsigned long dwFlags);

// Writes the SHA-256 of the data into the output (zeroed first; left zeroed when it is too small); returns 0.
// 0x0000000140BAC0C0
int sub_0000000140BAC0C0(const unsigned char* pData, unsigned long long nSize, unsigned char* pOut, unsigned long long nOutSize)
{
    unsigned long nParamSize = 4;
    unsigned long long hHash;
    unsigned long long hProv;
    hProv = 0;
    hHash = 0;
    unsigned long nHashSize = 0;
    unsigned long nOutLength = (unsigned long)nOutSize;
    memset(pOut, 0, nOutSize);
    if (CryptAcquireContextW(&hProv, 0, 0, 24, 0xF0000040))
    {
        if (CryptCreateHash(hProv, 0x800C, 0, 0, &hHash) && CryptHashData(hHash, pData, (unsigned long)nSize, 0)
            && CryptGetHashParam(hHash, 4, (unsigned char*)&nHashSize, &nParamSize, 0) && nOutSize >= nHashSize)
        {
            CryptGetHashParam(hHash, 2, pOut, &nOutLength, 0);
        }
        if (hHash)
            CryptDestroyHash(hHash);
        if (hProv)
            CryptReleaseContext(hProv, 0);
    }
    return 0;
}
