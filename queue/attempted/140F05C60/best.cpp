struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int unk0x0C;
    int nTypeId;                            // 0x10
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

extern int g_0000000141D38140;   // 0x0000000141D38140
struct Pair_14107B220
{
    char aData[0x10];
};
struct Table_14107B220
{
    unsigned int nHeaderCount;              // 0x00
    unsigned int nCount;                    // 0x04
    char unk0x08[0x10 - 0x08];
    Pair_14107B220 aPairs[1];               // 0x10

    SharedRef_0000000140614050* Find(unsigned int nIndex)
    {
        SharedRef_0000000140614050* pRefs = GetRefs();
        return nIndex != g_0000000141D38140 && nIndex < nCount ? &pRefs[nIndex] : nullptr;
    }
    SharedRef_0000000140614050* GetRefs() { return (SharedRef_0000000140614050*)&aPairs[nHeaderCount]; }
};
inline bool Agree_140F05C60(const Shared_0000000140614050* pDefault, const Shared_0000000140614050* pValue)
{
    return !pDefault || pDefault->nTypeId == pValue->nTypeId;
}
struct Field_140F05C60
{
    char unk0x000[0x138];
    Shared_0000000140614050* pDefault;      // 0x138
};
struct Slot_140F05C60
{
    char unk0x000[0x108];
    Field_140F05C60* pField;                // 0x108
};
struct Layout_140F05C60
{
    char unk0x00[0x98];
    Slot_140F05C60** ppSlots;               // 0x98
};
struct Source_14107B220
{
    char unk0x00[0x78];
    void* pArg;                             // 0x78
};
struct Entry_14107B220
{
    char unk0x00[0x28];
    Table_14107B220* pTable;                // 0x28
    char unk0x30[0x38 - 0x30];
    int nState;                             // 0x38
    char unk0x3C[0x40 - 0x3C];
    Source_14107B220* pSource;              // 0x40
};
bool sub_0000000140F05310(Entry_14107B220* pEntry, void* pArg, void* p2, void* p3, void* p4);   // 0x0000000140F05310
// An index into an array; a function that finds nothing returns the shared invalid index.
struct Index_140F06530
{
    int nValue;
};

// Stores the shared value (or the field's default when it is empty) in the entry's table, if the types agree.
// 0x0000000140F05C60
bool sub_0000000140F05C60(Entry_14107B220* pEntry, Index_140F06530 tIndex, const SharedRef_0000000140614050& tValue)
{
    const unsigned int nIndex = tIndex.nValue;
    Layout_140F05C60* pLayout = (Layout_140F05C60*)pEntry->pSource->pArg;
    if (!pLayout)
        return false;
    if (!pEntry->pTable && !sub_0000000140F05310(pEntry, pLayout, nullptr, nullptr, nullptr))
        return false;
    SharedRef_0000000140614050* pRef = pEntry->pTable->Find(nIndex);
    if (!pRef)
        return false;
    const unsigned long long nOffset = nIndex;
    Slot_140F05C60* pSlot = pLayout->ppSlots[nOffset];
    if (!pSlot)
        return false;
    Field_140F05C60* pField = pSlot->pField;
    if (!pField)
        return false;
    Shared_0000000140614050* pGiven = tValue.pShared;
    Shared_0000000140614050* pDefault = pField->pDefault;
    Shared_0000000140614050* pValue = pGiven ? pGiven : pDefault;
    if (!Agree_140F05C60(pDefault, pValue))
        return false;
    sub_000000014061D0E0(pRef, pValue);
    return true;
}
