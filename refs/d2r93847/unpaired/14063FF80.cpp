// When the entry is in state 3 for the given non-null owner (+0x10) and neither time (+0x20, +0x28) is set yet,
// stamps the current tick at +0x20. Written from the disassembly.

struct sub_000000014063FF80_Entry
{
    char _unk0x00[0xC];
    int nState;                                      // +0x0C
    void* pOwner;                                    // +0x10
    char _unk0x18[0x8];
    unsigned long long nTime20;                      // +0x20
    unsigned long long nTime28;                      // +0x28
};

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0

// 0x000000014063FF80
void sub_000000014063FF80(sub_000000014063FF80_Entry* pEntry, void* pOwner)
{
    if (pEntry->nState == 3 && pEntry->pOwner == pOwner && pOwner && !pEntry->nTime20 && !pEntry->nTime28)
    {
        pEntry->nTime20 = sub_000000014122C2C0();
    }
}
