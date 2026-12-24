void sub_0000000140752970(void* pObject);   // 0x0000000140752970

struct D2Frame1415ABC5CStrc
{
    char pad0x00[0x20];
    unsigned int nState;                // 0x20
    char aLocals[0x40];                 // 0x24
};

// Approximation of a compiler unwind funclet; the real code is emitted by /EH for its parent.
// 0x000000014151D56C
void sub_000000014151D56C(void* pUnused, D2Frame1415ABC5CStrc* pFrame)
{
    if (pFrame->nState & 2)
    {
        pFrame->nState &= ~2u;
        sub_0000000140752970(pFrame->aLocals + 4);
    }
}
