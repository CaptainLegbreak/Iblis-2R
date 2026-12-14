// Compares a name against the name of the record that a slot points to: 0 when the slot or record is inactive
// or the name sorts before it, 1 when equal, 2 when it sorts after.
struct Name_140C49BF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Record_140C49BF0
{
    char aUnk000[0x88];
    const char* pName;                      // 0x88
    char aUnk090[0x48];
    bool bReady;                            // 0xD8
    char aUnkD9[0x17];
    unsigned long long nNameSize;           // 0xF0
    char aUnkF8[0xCB0];
    bool bActive;                           // 0xDA8
    char aUnkDA9[0x07];
};

struct Slot_140C49BF0
{
    char aUnk00[0x70];
    long long nRecord;                      // 0x70
    bool bLinked;                           // 0x78
    char aUnk79[0x17];
    bool bUsed;                             // 0x90
    char aUnk91[0x07];
};

struct Context_140C49BF0
{
    char aUnk00000[0xD3B18];
    Record_140C49BF0* pRecords;             // 0xD3B18
};

int sub_0000000140BC6020(const char* pLeft, const char* pRight, unsigned long long nSize);   // 0x0000000140BC6020

// 0x0000000140C49BF0
int sub_0000000140C49BF0(Context_140C49BF0* pContext, Name_140C49BF0* pName, long long nSlot)
{
    Slot_140C49BF0* pSlot = &(*(Slot_140C49BF0**)((char*)pContext + 0x1E188))[nSlot];
    if (!pSlot->bUsed || !pSlot->bLinked)
        return 0;
    Record_140C49BF0* pRecord = &pContext->pRecords[pSlot->nRecord];
    if (!pRecord->bActive || !pRecord->bReady)
        return 0;
    int nCompare = (int)pName->nSize - (int)pRecord->nNameSize;
    if (nCompare == 0)
        nCompare = sub_0000000140BC6020(pName->pData, pRecord->pName, pRecord->nNameSize);
    if (nCompare < 0)
        return 0;
    return (nCompare != 0) + 1;
}
