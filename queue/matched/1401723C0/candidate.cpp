struct Object_0000000140172AC0 { char _unk0x00[0x80]; };
void sub_0000000140172AC0(Object_0000000140172AC0* pThis);   // 0x0000000140172AC0

struct Owner_1401723C0
{
    char _unk0x00[0x38];
    Object_0000000140172AC0* pFirst;   // 0x38
    Object_0000000140172AC0* pLast;    // 0x40
};

// Clears a vector of 0x80-byte elements.
// 0x00000001401723C0
void sub_00000001401723C0(Owner_1401723C0* pThis)
{
    Object_0000000140172AC0* pLast = pThis->pLast;
    for (Object_0000000140172AC0* p = pThis->pFirst; p != pLast; ++p)
        sub_0000000140172AC0(p);
    pThis->pLast = pThis->pFirst;
}
