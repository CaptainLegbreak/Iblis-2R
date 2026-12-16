// 0x00000001414FB9F0  lane 2r-djd1
// Passes one float to every child in an owner's child array, calling each child's fifth virtual with it.
struct Child_1414FB9F0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Update(float fValue);   // slot 0x20
};

struct Entry_1414FB9F0
{
    Child_1414FB9F0* pChild;             // +0x00
    void* pExtra;                        // +0x08
};

struct Owner_1414FB9F0
{
    char pad00[0x90];
    Entry_1414FB9F0* pEntries;           // +0x90
    unsigned long long nCount;           // +0x98
};

// 0x00000001414FB9F0
void sub_00000001414FB9F0(Owner_1414FB9F0* pOwner, float fValue)
{
    for (Entry_1414FB9F0* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nCount; ++pEntry)
        pEntry->pChild->Update(fValue);
}
