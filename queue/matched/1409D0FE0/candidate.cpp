
#include <cstring>

struct Hash_1409D0FE0
{
    char pad0[0x40];
    const unsigned char* pDigest;   // 0x40
};

struct Entry_1409D0FE0
{
    Hash_1409D0FE0* pHash;   // 0x00
};

struct Key_1409D0FE0
{
    void* pVtbl;             // 0x00
    Entry_1409D0FE0* pEntry;        // 0x08
};

struct Record_1409D0FE0
{
    char pad0[0x28];
    unsigned char* pRecord;   // 0x28 (digest at +0xD9)
};

struct Owner_1409D0FE0
{
    char pad0[0x20];
    Record_1409D0FE0* pData;   // 0x20
};

// 0x00000001409D0FE0
bool sub_00000001409D0FE0(Owner_1409D0FE0* pThis, Key_1409D0FE0* pKey)
{
    return memcmp(pThis->pData->pRecord + 0xD9, pKey->pEntry->pHash->pDigest, 0x20) != 0;
}
