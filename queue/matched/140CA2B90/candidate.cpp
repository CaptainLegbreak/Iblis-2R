// A loot-filter list checkbox: takes its lists, then shows whether its source's id is in the first or second list.
namespace
{
// The verified owner check, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
struct HashNode_14009C180 {
    HashNode_14009C180* pNext;   // 0x00
    int nKey;                    // 0x08
    int nValue;                  // 0x0C
};

struct HashTable_14009C180 {
    unsigned long long nBuckets;      // 0x00
    HashNode_14009C180** ppBuckets;   // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_14009C180* Find(int nKey) const
    {
        if (!ppBuckets)
            return 0;
        HashNode_14009C180** ppSlot = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (HashNode_14009C180* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Owner_140119F30 {
    unsigned char pad00[0x98];
    HashTable_14009C180 tTable;   // 0x98
};

// Returns whether the owner's hash table holds an entry for the key.
// 0x0000000140119F30
__declspec(noinline) bool sub_0000000140119F30(Owner_140119F30* pOwner, int nKey)
{
    return pOwner->tTable.Find(nKey) != 0;
}
}

struct IdNode_140CA2B90
{
    IdNode_140CA2B90* pNext;        // 0x00
    unsigned int nKey;              // 0x08
};

// A set of unsigned ids (a blz hash set).
struct IdSet_140CA2D70
{
    unsigned long long nBuckets;            // 0x00
    IdNode_140CA2B90** ppBuckets;           // 0x08
    char aData[0x58];

    IdNode_140CA2B90* Find(unsigned int nKey) const
    {
        if (!ppBuckets)
            return 0;
        unsigned long long k = nKey;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        IdNode_140CA2B90** ppSlot = &ppBuckets[k & (nBuckets - 1)];
        for (IdNode_140CA2B90* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Lists_140CA2D70
{
    char gap00[0x78];
    IdSet_140CA2D70 tFirst;         // 0x78
    IdSet_140CA2D70 tSecond;        // 0xE0
};

struct Kind_140CA2D70
{
    char gap0[8];
    bool bFirst;                    // 0x08
    char gap9[1];
    bool bOwnedOnly;                // 0x0A
};

struct Source_140CA2D70
{
    char gap00[0x80];
    unsigned int nId;               // 0x80
};

struct Parent_0000000140CA2D10
{
    char unk0x00[0x28];
    unsigned char nMode;   // 0x28
};

struct Tracker_140CA2D70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void SetChecked(bool bChecked, int nA, int nB);    // 0x10
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10();
    virtual void Slot11(); virtual void Slot12();
    virtual int GetOwnerKey();                                  // 0x68
    unsigned char nKind;            // 0x08
    char gap09[7];
    Kind_140CA2D70* pKind;          // 0x10
    char gap18[0x18];
    Parent_0000000140CA2D10* pParent;   // 0x30
    Lists_140CA2D70* pLists;        // 0x38
    Source_140CA2D70* pSource;      // 0x40

    void sub_0000000140CA2B90(Lists_140CA2D70* pNewLists, bool bForce);
};

// 0x0000000140CA2B90
void Tracker_140CA2D70::sub_0000000140CA2B90(Lists_140CA2D70* pNewLists, bool bForce)
{
    pLists = pNewLists;
    if (nKind == 3 || !pSource || !pKind)
        return;
    bool bAllowed = pKind->bOwnedOnly && pNewLists && nKind == 2 && *(void**)((char*)pNewLists + 0xA8)
        ? sub_0000000140119F30(reinterpret_cast<Owner_140119F30*>(pNewLists), GetOwnerKey())
        : true;
    if (!bForce && pParent->nMode == 1 && bAllowed)
    {
        SetChecked(true, 0, 0);
        return;
    }
    Lists_140CA2D70* pCurrent = pLists;
    bool bFirst = pKind->bFirst;
    Source_140CA2D70* pFrom = pSource;
    const IdSet_140CA2D70& tSet = bFirst ? pCurrent->tFirst : pCurrent->tSecond;
    const IdSet_140CA2D70* pSet = &tSet;
    unsigned int nId = pFrom->nId;
    if (pSet->Find(nId))
        SetChecked(true, 0, 0);
    else
        SetChecked(false, 0, 0);
}
