void sub_00000001407C3540(void* pObject);   // 0x00000001407C3540

struct D2Frame1415ABC5CStrc
{
    char pad0x00[0x20];
    unsigned int nState;                // 0x20
    char aLocals[0x40];                 // 0x24
};

// Approximation of a compiler unwind funclet; the real code is emitted by /EH for its parent.
// 0x00000001415ABC5C
void sub_00000001415ABC5C(void* pUnused, D2Frame1415ABC5CStrc* pFrame)
{
    if (pFrame->nState & 2)
    {
        pFrame->nState &= ~2u;
        sub_00000001407C3540(pFrame->aLocals + 4);
    }
}
