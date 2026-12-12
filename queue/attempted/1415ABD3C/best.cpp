void sub_00000001407C3540(void* pObject);   // 0x00000001407C3540

struct D2Frame1415ABD3CStrc
{
    char pad0x00[0x20];
    unsigned int nState;                // 0x20
    char aLocals[0x40];                 // 0x24
};

// Approximation of a compiler unwind funclet; the real code is emitted by /EH for its parent.
// 0x00000001415ABD3C
void sub_00000001415ABD3C(void* pUnused, D2Frame1415ABD3CStrc* pFrame)
{
    if (pFrame->nState & 2)
    {
        pFrame->nState &= ~2u;
        sub_00000001407C3540(pFrame->aLocals + 4);
    }
}
