struct Entry_141287C40
{
    char aData[0x68];
};

struct Owner_141287C40
{
    char pad00[0x58];
    Entry_141287C40* pEntries;          // 0x58
    unsigned long long nEntries;  // 0x60
    char pad68[0xC8];
    char tMember;                 // 0x130
};

struct Map_1405AC2F0
{
    void Clear();   // 0x00000001405AC2F0
};
void sub_000000014128D6C0(Entry_141287C40* pEntry);   // 0x000000014128D6C0

// Releases the member at 0x130, then destroys the entries from the back.
// 0x0000000141287C40
void sub_0000000141287C40(Owner_141287C40* pOwner)
{
    ((Map_1405AC2F0*)(&pOwner->tMember))->Clear();
    while (pOwner->nEntries)
    {
        --pOwner->nEntries;
        sub_000000014128D6C0(&pOwner->pEntries[pOwner->nEntries]);
    }
}
