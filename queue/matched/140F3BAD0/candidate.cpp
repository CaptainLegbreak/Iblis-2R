// Swaps the contents of two objects field by field (everything after the first 16 bytes).
template <typename T>
static __forceinline void Swap_0000000140F3BAD0(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

struct Object_0000000140F3BAD0
{
    void* p00;              // 0x00
    void* p08;              // 0x08
    void* p10;              // 0x10
    int n18;                // 0x18
    int n1C;                // 0x1C
    void* p20;              // 0x20
    int n28;                // 0x28
    int n2C;                // 0x2C
    int n30;                // 0x30
    void* p38;              // 0x38
    int n40;                // 0x40
    int n44;                // 0x44
    void* p48;              // 0x48
    int n50;                // 0x50
    int n54;                // 0x54
};

// 0x0000000140F3BAD0
void sub_0000000140F3BAD0(Object_0000000140F3BAD0* pThis, Object_0000000140F3BAD0* pOther)
{
    Swap_0000000140F3BAD0(pThis->p10, pOther->p10);
    Swap_0000000140F3BAD0(pThis->n18, pOther->n18);
    Swap_0000000140F3BAD0(pThis->n1C, pOther->n1C);
    Swap_0000000140F3BAD0(pThis->p20, pOther->p20);
    Swap_0000000140F3BAD0(pThis->n28, pOther->n28);
    Swap_0000000140F3BAD0(pThis->n2C, pOther->n2C);
    Swap_0000000140F3BAD0(pThis->n30, pOther->n30);
    Swap_0000000140F3BAD0(pThis->p38, pOther->p38);
    Swap_0000000140F3BAD0(pThis->n40, pOther->n40);
    Swap_0000000140F3BAD0(pThis->n44, pOther->n44);
    Swap_0000000140F3BAD0(pThis->p48, pOther->p48);
    Swap_0000000140F3BAD0(pThis->n50, pOther->n50);
    Swap_0000000140F3BAD0(pThis->n54, pOther->n54);
}
