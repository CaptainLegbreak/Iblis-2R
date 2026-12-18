// D2R-only: whether the 32-byte hash at +0xD9 differs from the one the other record points to. Written from the
// disassembly.

extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, unsigned long long nSize);

struct Unk_14109F420_Data
{
    char _unk0x00[0x40];
    const unsigned char* pHash;                      // +0x40
};

struct Unk_14109F420_Ref
{
    Unk_14109F420_Data* pData;                       // +0x00
};

struct Unk_14109F420
{
    char _unk0x00[0xD9];
    unsigned char aHash[0x20];                       // +0xD9
};

// 0x000000014109F420
bool sub_000000014109F420(Unk_14109F420* pThis, Unk_14109F420_Ref* const* ppOther)
{
    return memcmp(pThis->aHash, (*ppOther)->pData->pHash, sizeof(pThis->aHash)) != 0;
}
