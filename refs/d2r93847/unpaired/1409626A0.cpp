struct sub_00000001409626A0_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_00000001409626A0_Self
{
    char _unk0x00[0x38];
    sub_00000001409626A0_Vector tItems;              // +0x38
};

void sub_0000000140961FD0(sub_00000001409626A0_Vector* pVector, void* pFirst, void* pLast);   // 0x0000000140961FD0

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x00000001409626A0
void sub_00000001409626A0(sub_00000001409626A0_Self* pSelf)
{
    sub_00000001409626A0_Vector* pItems = &pSelf->tItems;
    sub_0000000140961FD0(pItems, pItems->pFirst, pItems->pLast);
    pItems->pLast = pItems->pFirst;
}
