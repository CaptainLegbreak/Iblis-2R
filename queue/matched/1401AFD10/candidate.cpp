struct Object_00000001401B0410 { char _unk0x00[0x80]; };
void sub_00000001401B0410(Object_00000001401B0410* pThis);   // 0x00000001401B0410

struct Owner_1401AFD10
{
    char _unk0x00[0x38];
    Object_00000001401B0410* pFirst;   // 0x38
    Object_00000001401B0410* pLast;    // 0x40
};

// Clears a vector of 0x80-byte elements.
// 0x00000001401AFD10
void sub_00000001401AFD10(Owner_1401AFD10* pThis)
{
    Object_00000001401B0410* pLast = pThis->pLast;
    for (Object_00000001401B0410* p = pThis->pFirst; p != pLast; ++p)
        sub_00000001401B0410(p);
    pThis->pLast = pThis->pFirst;
}
