extern "C" __declspec(dllimport) int __stdcall CryptGetHashParam(unsigned long long hHash, unsigned long dwParam, unsigned char* pbData, unsigned long* pdwDataLen, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall CryptDestroyHash(unsigned long long hHash);
extern "C" __declspec(dllimport) int __stdcall CryptReleaseContext(unsigned long long hProv, unsigned long dwFlags);

struct Hasher_140BB41A0
{
    unsigned long long hProv;   // 0x00
    unsigned long long hHash;   // 0x08
};

// 0x0000000140BB41A0
void sub_0000000140BB41A0(unsigned char* pDigest, Hasher_140BB41A0* pHasher)
{
    unsigned long nLength = 0;
    CryptGetHashParam(pHasher->hHash, 2, 0, &nLength, 0);
    if (nLength == 0x20)
        CryptGetHashParam(pHasher->hHash, 2, pDigest, &nLength, 0);
    if (pHasher->hHash)
        CryptDestroyHash(pHasher->hHash);
    if (pHasher->hProv)
        CryptReleaseContext(pHasher->hProv, 0);
}
