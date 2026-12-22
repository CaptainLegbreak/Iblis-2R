// Looks up the entry (0x98 bytes) at the given index and the record (0xDB0 bytes) it points to; when both are
// active, compares the key with the record's name: 0 when inactive or less, 1 when equal, 2 when greater.
struct Entry_140C49BF0
{
    char _unk0x00[0x70];
    long long nRecord;                      // 0x70
    bool bLinked;                           // 0x78
    char _unk0x79[0x17];
    bool bActive;                           // 0x90
    char _unk0x91[0x07];
};
struct Record_140C49BF0
{
    char _unk0x00[0x88];
    const char* pName;                      // 0x88
    char _unk0x90[0xD8 - 0x90];
    bool bEnabled;                          // 0xD8
    char _unk0xD9[0xF0 - 0xD9];
    unsigned long long nNameSize;           // 0xF0
    char _unk0xF8[0xDA8 - 0xF8];
    bool bValid;                            // 0xDA8
    char _unk0xDA9[0x07];
};
struct World_140C49BF0
{
    char _unk0x00[0x1E188];
    Entry_140C49BF0* pEntries;              // 0x1E188
    char _unk0x1E190[0xD3B18 - 0x1E190];
    Record_140C49BF0* pRecords;             // 0xD3B18
};
struct Text_140C49BF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

int sub_0000000140BC6020(const char*, const char*, unsigned long long);   // 0x0000000140BC6020

inline int Compare_140C49BF0(const Text_140C49BF0* pKey, const Record_140C49BF0* pRecord)
{
    int nResult = (int)pKey->nSize - (int)pRecord->nNameSize;
    if (nResult == 0)
        nResult = sub_0000000140BC6020(pKey->pData, pRecord->pName, pRecord->nNameSize);
    return nResult;
}

// 0x0000000140C49BF0
int sub_0000000140C49BF0(World_140C49BF0* pWorld, const Text_140C49BF0* pKey, long long nIndex)
{
    int nOrder = 0;
    if (pWorld->pEntries[nIndex].bActive && pWorld->pEntries[nIndex].bLinked)
    {
        Record_140C49BF0* pRecord = &pWorld->pRecords[pWorld->pEntries[nIndex].nRecord];
        auto value = pRecord->bValid && pRecord->bEnabled;
        if (value)
        {
            int nResult = Compare_140C49BF0(pKey, pRecord);
            if (nResult >= 0)
                nOrder = (nResult != 0) + 1;
        }
    }
    return nOrder;
}
