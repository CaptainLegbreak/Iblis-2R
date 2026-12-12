void sub_00000001407C3540(void* pObject);   // 0x00000001407C3540

struct D2Frame1415ABE10Strc
{
    char pad0x00[0x20];
    unsigned int nState;                // 0x20
    char aLocals[0x40];                 // 0x24
};

// Approximation of a compiler unwind funclet; the real code is emitted by /EH for its parent.
// 0x00000001415ABE10
void sub_00000001415ABE10(void* pUnused, D2Frame1415ABE10Strc* pFrame)
{
    if (pFrame->nState & 2)
    {
        pFrame->nState &= ~2u;
        sub_00000001407C3540(pFrame->aLocals + 4);
    }
}
