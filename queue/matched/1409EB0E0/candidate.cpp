
#include <cstring>

struct Hash_1409EB0E0
{
    char pad0[0x40];
    const unsigned char* pDigest;   // 0x40
};

struct Entry_1409EB0E0
{
    Hash_1409EB0E0* pHash;   // 0x00
};

struct Key_1409EB0E0
{
    void* pVtbl;             // 0x00
    Entry_1409EB0E0* pEntry;        // 0x08
};

struct Record_1409EB0E0
{
    char pad0[0x20];
    unsigned char* pRecord;   // 0x20 (digest at +0xD9)
};

struct Owner_1409EB0E0
{
    char pad0[0x30];
    Record_1409EB0E0* pData;   // 0x30
};

// 0x00000001409EB0E0
bool sub_00000001409EB0E0(Owner_1409EB0E0* pThis, Key_1409EB0E0* pKey)
{
    return memcmp(pThis->pData->pRecord + 0xD9, pKey->pEntry->pHash->pDigest, 0x20) != 0;
}
