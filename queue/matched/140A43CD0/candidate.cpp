extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct Hash_140A43CD0
{
    char pad0[0x40];
    const unsigned char* pDigest;   // 0x40
};

struct Entry_140A43CD0
{
    Hash_140A43CD0* pHash;   // 0x00
};

struct Key_140A43CD0
{
    void* pVtbl;             // 0x00
    Entry_140A43CD0* pEntry;        // 0x08
};

struct Record_140A43CD0
{
    char pad0[0x28];
    unsigned char* pRecord;   // 0x28 (digest at +0xD9)
};

struct Owner_140A43CD0
{
    char pad0[0x20];
    Record_140A43CD0* pData;   // 0x20
};

// 0x0000000140A43CD0
bool sub_0000000140A43CD0(Owner_140A43CD0* pThis, Key_140A43CD0* pKey)
{
    return memcmp(pThis->pData->pRecord + 0xD9, pKey->pEntry->pHash->pDigest, 0x20) != 0;
}
