// Ported from D2R 93847 0x00000001419FE1D0 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// Runs 0x140D27AD0 on the +0x10 object once, when the pending flag at +0x120 is set, and clears the flag. Written
// from the disassembly.

struct sub_0000000141340D80_Self
{
    char _unk0x000[0x10];
    void* pObject;                                   // +0x10
    char _unk0x018[0x108];
    bool bPending;                                   // +0x120
};

struct Connection_140822BE0;
void sub_000000014081FE40(Connection_140822BE0* pConnection);   // 0x000000014081FE40

// 0x0000000141340D80
void sub_0000000141340D80(sub_0000000141340D80_Self* pSelf)
{
    if (pSelf->pObject && pSelf->bPending)
    {
        sub_000000014081FE40((Connection_140822BE0*)pSelf->pObject);
        pSelf->bPending = false;
    }
}
