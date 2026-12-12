extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct Hash_140A5DE20
{
    char pad0[0x40];
    const unsigned char* pDigest;   // 0x40
};

struct Entry_140A5DE20
{
    Hash_140A5DE20* pHash;   // 0x00
};

struct Key_140A5DE20
{
    void* pVtbl;             // 0x00
    Entry_140A5DE20* pEntry;        // 0x08
};

struct Record_140A5DE20
{
    char pad0[0x20];
    unsigned char* pRecord;   // 0x20 (digest at +0xD9)
};

struct Owner_140A5DE20
{
    char pad0[0x30];
    Record_140A5DE20* pData;   // 0x30
};

// 0x0000000140A5DE20
bool sub_0000000140A5DE20(Owner_140A5DE20* pThis, Key_140A5DE20* pKey)
{
    return memcmp(pThis->pData->pRecord + 0xD9, pKey->pEntry->pHash->pDigest, 0x20) != 0;
}
