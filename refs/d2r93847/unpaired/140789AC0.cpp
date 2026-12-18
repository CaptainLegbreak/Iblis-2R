struct sub_0000000140789AC0_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_0000000140789AC0_Self
{
    char _unk0x00[0x38];
    sub_0000000140789AC0_Vector tItems;              // +0x38
};

void sub_00000001406D13D0(void* pFirst, void* pLast, sub_0000000140789AC0_Vector* pVector);   // 0x00000001406D13D0

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x0000000140789AC0
void sub_0000000140789AC0(sub_0000000140789AC0_Self* pSelf)
{
    sub_0000000140789AC0_Vector* pItems = &pSelf->tItems;
    sub_00000001406D13D0(pItems->pFirst, pItems->pLast, pItems);
    pItems->pLast = pItems->pFirst;
}
