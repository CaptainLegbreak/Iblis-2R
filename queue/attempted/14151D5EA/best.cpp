void sub_0000000140752970(void* pObject);   // 0x0000000140752970

struct D2Frame1415ABCDAStrc
{
    char pad0x00[0x20];
    unsigned int nState;                // 0x20
    char aLocals[0x40];                 // 0x24
};

// Approximation of a compiler unwind funclet; the real code is emitted by /EH for its parent.
// 0x000000014151D5EA
void sub_000000014151D5EA(void* pUnused, D2Frame1415ABCDAStrc* pFrame)
{
    if (pFrame->nState & 2)
    {
        pFrame->nState &= ~2u;
        sub_0000000140752970(pFrame->aLocals + 4);
    }
}
