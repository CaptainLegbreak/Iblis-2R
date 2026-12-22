// Deletes a cache file: its name is the key in big-endian hex plus ".lru", joined to the directory.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned __int64 __cdecl _byteswap_uint64(unsigned __int64 nValue);
#pragma intrinsic(_byteswap_uint64)

void sub_0000000140BC6E70(char* szBuffer, int nBufferSize, const char* szDirectory, const char* szFileName);   // 0x0000000140BC6E70
unsigned long sub_0000000140BC6340(const char* path);   // 0x0000000140BC6340
extern const char g_00000001416A9258[];   // 0x00000001416A9258 ("0123456789abcdef")

// Writes the bytes as lowercase hex, while room is left, and terminates the text; an incomplete one is emptied.
static inline void ToHex_140B6AE10(const unsigned char* pData, unsigned long long nSize, char* pOut, long long nRoom)
{
    char* pEnd = pOut + nRoom;
    char* p = pOut;
    for (unsigned long long i = 0; p < pEnd; ++i)
    {
        if (i >= nSize || nRoom < 2)
            break;
        p[0] = g_00000001416A9258[pData[i] >> 4];
        p[1] = g_00000001416A9258[pData[i] & 15];
        p += 2;
        nRoom -= 2;
    }
    if (p != pOut + nSize * 2)
        pOut[0] = 0;
    else
        *p = 0;
}

// 0x0000000140B6AE10
void sub_0000000140B6AE10(unsigned long long nKey, const char* szDirectory)
{
    if (!nKey)
        return;
    unsigned long long nBigEndian = _byteswap_uint64(nKey);
    struct
    {
        char szHex[16];
        char szExtension[4];
    } tName;
    ToHex_140B6AE10((const unsigned char*)&nBigEndian, 8, tName.szHex, 20);
    memcpy(tName.szExtension, ".lru", 5);
    char szPath[780];
    sub_0000000140BC6E70(szPath, 780, szDirectory, tName.szHex);
    sub_0000000140BC6340(szPath);
}
