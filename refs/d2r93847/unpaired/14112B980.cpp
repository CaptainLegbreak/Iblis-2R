// D2R-only: releases the owned object, then runs the base cleanup. Written from the disassembly.

struct Unk_14112B980_Owned
{
    virtual void* Release(unsigned int nFlags) = 0;
};

struct Unk_14112B980
{
    void* pUnk0;                    // +0x00
    Unk_14112B980_Owned* pOwned;    // +0x08
};

void sub_0000000141A64A20(void* pThis);   // 0x0000000141A64A20

// 0x000000014112B980
void sub_000000014112B980(Unk_14112B980* pThis)
{
    if (pThis->pOwned)
    {
        pThis->pOwned->Release(1);
    }
    sub_0000000141A64A20(pThis);
}
