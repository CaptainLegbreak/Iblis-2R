extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Allocator_B33C30
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
#pragma pack(push, 1)
struct Key_0000000140AF3110
{
    unsigned long long nId;                 // 0x00
    unsigned char nType;                    // 0x08
};
#pragma pack(pop)
#pragma pack(push, 4)
struct Entry_B33C30
{
    Key_0000000140AF3110 tKey;              // 0x00
    int nValue;                             // 0x0C
};
struct Record_140AF2A70
{
    unsigned int nPrevious;                    // 0x00
    int nNext;                              // 0x04
    Key_0000000140AF3110 tKey;              // 0x08
    unsigned char aUnused[3];               // 0x11
};
struct Header_140AF2A70
{
    char a00[0x14];
    unsigned int nLast;                          // 0x14
    int nFirst;                             // 0x18
    Record_140AF2A70 aRecords[1];           // 0x1C
};
#pragma pack(pop)

// A chained hash table: buckets, entries with their next links, and the allocator.
struct Table_B33C30
{
    unsigned int* buckets;                  // 0x00
    Entry_B33C30* entries;                  // 0x08
    unsigned int* next;                     // 0x10
    Allocator_B33C30* allocator;            // 0x18
    unsigned int capacity;                  // 0x20
    unsigned int count;                     // 0x24
    unsigned int entryCapacity;             // 0x28
};
void sub_0000000140AB9C70(Table_B33C30* p, unsigned int required);   // 0x0000000140AB9C70
void sub_0000000140AF3030(Table_B33C30* p, unsigned int nRequired);   // 0x0000000140AF3030
struct Table_0000000140AF3110;
int sub_0000000140AF3110(Table_0000000140AF3110* pTable, const Key_0000000140AF3110* pKey, unsigned int nBucket);   // 0x0000000140AF3110

struct System_140AF28D0
{
    Allocator_B33C30* pAllocator;           // 0x00
};
struct Entry_140AF28D0
{
    System_140AF28D0* pSystem;              // 0x00
    unsigned long long nKey;                // 0x08
    unsigned long long nPreviousKey;        // 0x10
    char unk0x18[0x10];
    char* pBuffer;                          // 0x28
    char* pData;                            // 0x30: end of the bytes
    char* pLimit;                           // 0x38
    char unk0x40[0x10];
    Table_B33C30 tTable;                    // 0x50

    int sub_0000000140AF28D0();   // 0x0000000140AF28D0
    void sub_0000000140AF2A70(const Key_0000000140AF3110& tKey);
};

inline void Insert(Table_B33C30* pTable, const Key_0000000140AF3110& tKey, int nValue)
{
    const unsigned int nBucket = (pTable->capacity - 1) & (unsigned int)tKey.nId;
    if (sub_0000000140AF3110(reinterpret_cast<Table_0000000140AF3110*>(pTable), &tKey, nBucket) != -1)
        return;
    const unsigned int nEntry = pTable->count;
    if (nEntry == pTable->entryCapacity)
        sub_0000000140AF3030(pTable, pTable->entryCapacity * 2);
    pTable->next[nEntry] = pTable->buckets[nBucket];
    pTable->buckets[nBucket] = nEntry;
    ++pTable->count;
    Entry_B33C30* pEntry = &pTable->entries[nEntry];
    pEntry->tKey = tKey;
    pEntry->nValue = nValue;
    if (pTable->count > pTable->capacity)
        sub_0000000140AB9C70(pTable, pTable->capacity * 2);
}

// Adds a key to the end of the log's list of used records, in a buffer that grows by a megabyte, and writes the log out when
// the buffer is full.
// 0x0000000140AF2A70
void Entry_140AF28D0::sub_0000000140AF2A70(const Key_0000000140AF3110& tKey)
{
    
    if (pData == pLimit)
    {
        const unsigned int nUsed = (unsigned int)(pLimit - pBuffer);
        const unsigned int nSize = nUsed + 0xFFFF0;
        char* pNew = static_cast<char*>(pSystem->pAllocator->Alloc(nSize, 16));
        memcpy(pNew, pBuffer, nUsed);
        pSystem->pAllocator->Free(pBuffer);
        pBuffer = pNew;
        pData = pNew + nUsed;
        pLimit = pNew + nSize;
    }
    Header_140AF2A70* pHeader = reinterpret_cast<Header_140AF2A70*>(pBuffer);
    Record_140AF2A70* pRecord = reinterpret_cast<Record_140AF2A70*>(pData);
    Record_140AF2A70* pRecords = pHeader->aRecords;
    pRecord->tKey = tKey;
    memset(pRecord->aUnused, 0, 3);
    const int nIndex = (int)(pRecord - pRecords);
    Insert(&tTable, tKey, nIndex);
    const unsigned int nLast = pHeader->nLast;
    if (nLast == -1)
    {
        pRecord->nPrevious = -1;
        pRecord->nNext = -1;
        pHeader->nLast = nIndex;
        pHeader->nFirst = nIndex;
    }
    else
    {
        pRecord->nPrevious = nLast;
        pHeader->nLast = nIndex;
        pRecords[nLast].nNext = nIndex;
        pRecord->nNext = -1;
    } 
    pData += sizeof(Record_140AF2A70);
    if (pData == pLimit)
    {
        nPreviousKey = nKey;
        nKey = nKey + 1 != 0 ? nKey + 1 : nKey + 2;
        sub_0000000140AF28D0();
    }
}
