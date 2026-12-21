extern "C" __declspec(dllimport) int __stdcall CryptAcquireContextW(unsigned long long* phProv, const wchar_t* szContainer, const wchar_t* szProvider, unsigned long dwProvType, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptCreateHash(unsigned long long hProv, unsigned int Algid, unsigned long long hKey, unsigned long dwFlags, unsigned long long* phHash);
extern "C" __declspec(dllimport) int __stdcall CryptHashData(unsigned long long hHash, const unsigned char* pbData, unsigned long dwDataLen, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptGetHashParam(unsigned long long hHash, unsigned long dwParam, unsigned char* pbData, unsigned long* pdwDataLen, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptDestroyHash(unsigned long long hHash);
extern "C" __declspec(dllimport) int __stdcall CryptReleaseContext(unsigned long long hProv, unsigned long dwFlags);

// SHA-256 of a buffer through CryptoAPI (PROV_RSA_AES, verify-only silent context).
struct Hasher_140BB41A0
{
    union
    {
        struct
        {
            unsigned long long hProv;   // 0x00
            unsigned long long hHash;   // 0x08
        };
        unsigned char aRaw[16];
    };

    Hasher_140BB41A0()
    {
        if (CryptAcquireContextW((unsigned long long*)aRaw, 0, 0, 0x18, 0xF0000040))
            CryptCreateHash(hProv, 0x800C, 0, 0, &hHash);
    }
    void Update(const unsigned char* pData, unsigned long nLength)
    {
        CryptHashData(hHash, pData, nLength, 0);
    }
    void Final(unsigned char* pDigest)
    {
        unsigned long nLength = 0;
        CryptGetHashParam(hHash, 2, 0, &nLength, 0);
        if (nLength == 0x20)
            CryptGetHashParam(hHash, 2, pDigest, &nLength, 0);
        if (hHash)
            CryptDestroyHash(hHash);
        if (hProv)
            CryptReleaseContext(hProv, 0);
    }
};

// 0x0000000140BB4230
void sub_0000000140BB4230(unsigned char* pDigest, const unsigned char* pData, unsigned long nLength)
{
    Hasher_140BB41A0 tHasher;
    tHasher.Update(pData, nLength);
    tHasher.Final(pDigest);
}
