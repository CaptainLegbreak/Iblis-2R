struct Entry_14130D120
{
    char aData[0x68];
};

struct Owner_14130D120
{
    char pad00[0x58];
    Entry_14130D120* pEntries;          // 0x58
    unsigned long long nEntries;  // 0x60
    char pad68[0xC8];
    char tMember;                 // 0x130
};

struct Map_14061BAD0
{
    void Clear();   // 0x000000014061BAD0
};
void sub_0000000141313C50(Entry_14130D120* pEntry);   // 0x0000000141313C50

// Releases the member at 0x130, then destroys the entries from the back.
// 0x000000014130D120
void sub_000000014130D120(Owner_14130D120* pOwner)
{
    ((Map_14061BAD0*)(&pOwner->tMember))->Clear();
    while (pOwner->nEntries)
    {
        --pOwner->nEntries;
        sub_0000000141313C50(&pOwner->pEntries[pOwner->nEntries]);
    }
}
