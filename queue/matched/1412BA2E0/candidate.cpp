// Ported from D2R 93847 0x00000001419FE1D0 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// Runs 0x140D27AD0 on the +0x10 object once, when the pending flag at +0x120 is set, and clears the flag. Written
// from the disassembly.

struct sub_00000001412BA2E0_Self
{
    char _unk0x000[0x10];
    void* pObject;                                   // +0x10
    char _unk0x018[0x108];
    bool bPending;                                   // +0x120
};

struct Connection_1407B1AC0;
void sub_00000001407AED20(Connection_1407B1AC0* pConnection);   // 0x00000001407AED20

// 0x00000001412BA2E0
void sub_00000001412BA2E0(sub_00000001412BA2E0_Self* pSelf)
{
    if (pSelf->pObject && pSelf->bPending)
    {
        sub_00000001407AED20((Connection_1407B1AC0*)pSelf->pObject);
        pSelf->bPending = false;
    }
}
