struct sub_0000000140789D80_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_0000000140789D80_Self
{
    char _unk0x00[0x38];
    sub_0000000140789D80_Vector tItems;              // +0x38
};

void sub_00000001407864D0(sub_0000000140789D80_Vector* pVector, void* pFirst, void* pLast);   // 0x00000001407864D0

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x0000000140789D80
void sub_0000000140789D80(sub_0000000140789D80_Self* pSelf)
{
    sub_0000000140789D80_Vector* pItems = &pSelf->tItems;
    sub_00000001407864D0(pItems, pItems->pFirst, pItems->pLast);
    pItems->pLast = pItems->pFirst;
}
