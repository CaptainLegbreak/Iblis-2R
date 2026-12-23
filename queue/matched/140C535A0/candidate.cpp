// Looks up the entry (0x98 bytes) at the given index and the record (0xDB0 bytes) it points to; when both are
// active, compares the key with the record's key: 0 when inactive or less, 1 when equal, 2 when greater.
struct Entry_140C535A0
{
    char _unk0x00[0x70];
    long long nRecord;                      // 0x70
    bool bLinked;                           // 0x78
    char _unk0x79[0x17];
    bool bActive;                           // 0x90
    char _unk0x91[0x07];
};

struct Record_140C535A0
{
    char _unk0x00[0x10];
    void* pKey;                             // 0x10
    char _unk0x18[0x50];
    bool bEnabled;                          // 0x68
    char _unk0x69[0xD3F];
    bool bValid;                            // 0xDA8
    char _unk0xDA9[0x07];
};

struct World_140C535A0
{
    char _unk0x00[0x1E188];
    Entry_140C535A0* pEntries;              // 0x1E188
    char _unk0x1E190[0xB5988];
    Record_140C535A0* pRecords;             // 0xD3B18
};

struct Owner_140C535A0
{
    void* p00;                              // 0x00
    World_140C535A0* pWorld;                // 0x08
};

int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond);   // 0x0000000140BC5FB0

// 0x0000000140C535A0
int sub_0000000140C535A0(Owner_140C535A0* pOwner, void** ppKey, long long* pIndex)
{
    World_140C535A0* pWorld = pOwner->pWorld;
    long long nIndex = *pIndex;
    void* pKey = *ppKey;
    int nOrder = 0;
    if (pWorld->pEntries[nIndex].bActive && pWorld->pEntries[nIndex].bLinked)
    {
        Record_140C535A0* pRecord = &pWorld->pRecords[pWorld->pEntries[nIndex].nRecord];
        auto value = pRecord->bValid && pRecord->bEnabled;
        if (value)
        {
            int nResult = sub_0000000140BC5FB0((const char*)pKey, (const char*)pRecord->pKey);
            if (nResult >= 0)
                nOrder = (nResult != 0) + 1;
        }
    }
    return nOrder;
}
