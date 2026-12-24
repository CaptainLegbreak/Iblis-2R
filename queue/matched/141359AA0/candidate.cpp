extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct IItem_141359AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
};

struct Record_141359AA0
{
    const void* pVtbl;                      // 0x00
    char* pText;                            // 0x08
    long long nTextLength;                  // 0x10
    char unk0x18[0x30 - 0x18];
    int nValue;                             // 0x30
    char unk0x34[0x38 - 0x34];
    IItem_141359AA0** ppItems;              // 0x38
    int nItemCount;                         // 0x40
    char unk0x44[0x50 - 0x44];
    int nFlags;                             // 0x50
};

struct ItemList_141359AA0
{
    IItem_141359AA0** ppItems;
    int nCount;
};

__forceinline void ClearItems_141359AA0(Record_141359AA0* pRecord)
{
    ItemList_141359AA0* pList = (ItemList_141359AA0*)&pRecord->ppItems;
    for (int i = 0; i < pList->nCount; ++i)
        pList->ppItems[i]->Clear();
    pRecord->nItemCount = 0;
}

// Clears the record: resets the flags, clears every item and empties the list, zeroes the value and empties the text.
// 0x0000000141359AA0
void sub_0000000141359AA0(Record_141359AA0* pRecord)
{
    pRecord->nFlags = 0;
    ClearItems_141359AA0(pRecord);
    memset(&pRecord->nValue, 0, sizeof(pRecord->nValue));
    pRecord->pText[0] = '\0';
    pRecord->nTextLength = 0;
}
