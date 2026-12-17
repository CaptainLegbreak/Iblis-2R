// Runs 0x140D27AD0 on the +0x10 object once, when the pending flag at +0x120 is set, and clears the flag. Written
// from the disassembly.

struct sub_00000001419FE1D0_Self
{
    char _unk0x000[0x10];
    void* pObject;                                   // +0x10
    char _unk0x018[0x108];
    bool bPending;                                   // +0x120
};

void sub_0000000140D27AD0(void* pObject);   // 0x0000000140D27AD0

// 0x00000001419FE1D0
void sub_00000001419FE1D0(sub_00000001419FE1D0_Self* pSelf)
{
    if (pSelf->pObject && pSelf->bPending)
    {
        sub_0000000140D27AD0(pSelf->pObject);
        pSelf->bPending = false;
    }
}
