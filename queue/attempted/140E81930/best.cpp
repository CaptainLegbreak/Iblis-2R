struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int unk0x0C;
    int nTypeId;                            // 0x10
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Pair_140FF6F50
{
    char aData[0x10];
};
struct Table_140FF6F50
{
    unsigned int nHeaderCount;              // 0x00
    unsigned int nCount;                    // 0x04
    char unk0x08[0x10 - 0x08];
    Pair_140FF6F50 aPairs[1];               // 0x10

    SharedRef_00000001405A5060* Find(unsigned int nIndex)
    {
        SharedRef_00000001405A5060* pRefs = GetRefs();
        return nIndex != g_0000000141C48F60 && nIndex < nCount ? &pRefs[nIndex] : nullptr;
    }
    SharedRef_00000001405A5060* GetRefs() { return (SharedRef_00000001405A5060*)&aPairs[nHeaderCount]; }
};
inline bool Agree_140E81930(const Shared_00000001405A5060* pDefault, const Shared_00000001405A5060* pValue)
{
    return !pDefault || pDefault->nTypeId == pValue->nTypeId;
}
struct Field_140E81930
{
    char unk0x000[0x138];
    Shared_00000001405A5060* pDefault;      // 0x138
};
struct Slot_140E81930
{
    char unk0x000[0x108];
    Field_140E81930* pField;                // 0x108
};
struct Layout_140E81930
{
    char unk0x00[0x98];
    Slot_140E81930** ppSlots;               // 0x98
};
struct Source_140FF6F50
{
    char unk0x00[0x78];
    void* pArg;                             // 0x78
};
struct Entry_140FF6F50
{
    char unk0x00[0x28];
    Table_140FF6F50* pTable;                // 0x28
    char unk0x30[0x38 - 0x30];
    int nState;                             // 0x38
    char unk0x3C[0x40 - 0x3C];
    Source_140FF6F50* pSource;              // 0x40
};
bool sub_0000000140E80FE0(Entry_140FF6F50* pEntry, void* pArg, void* p2, void* p3, void* p4);   // 0x0000000140E80FE0
// An index into an array; a function that finds nothing returns the shared invalid index.
struct Index_140E82200
{
    int nValue;
};

// Stores the shared value (or the field's default when it is empty) in the entry's table, if the types agree.
// 0x0000000140E81930
bool sub_0000000140E81930(Entry_140FF6F50* pEntry, Index_140E82200 tIndex, const SharedRef_00000001405A5060& tValue)
{
    const unsigned int nIndex = tIndex.nValue;
    Layout_140E81930* pLayout = (Layout_140E81930*)pEntry->pSource->pArg;
    if (!pLayout)
        return false;
    if (!pEntry->pTable && !sub_0000000140E80FE0(pEntry, pLayout, nullptr, nullptr, nullptr))
        return false;
    SharedRef_00000001405A5060* pRef = pEntry->pTable->Find(nIndex);
    if (!pRef)
        return false;
    const unsigned long long nOffset = nIndex;
    Slot_140E81930* pSlot = pLayout->ppSlots[nOffset];
    if (!pSlot)
        return false;
    Field_140E81930* pField = pSlot->pField;
    if (!pField)
        return false;
    Shared_00000001405A5060* pGiven = tValue.pShared;
    Shared_00000001405A5060* pDefault = pField->pDefault;
    Shared_00000001405A5060* pValue = pGiven ? pGiven : pDefault;
    if (!Agree_140E81930(pDefault, pValue))
        return false;
    sub_00000001405AD780(pRef, pValue);
    return true;
}
