struct sub_0000000140789900_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_0000000140789900_Self
{
    char _unk0x00[0x38];
    sub_0000000140789900_Vector tItems;              // +0x38
};

void sub_0000000140786350(sub_0000000140789900_Vector* pVector, void* pFirst, void* pLast);   // 0x0000000140786350

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x0000000140789900
void sub_0000000140789900(sub_0000000140789900_Self* pSelf)
{
    sub_0000000140789900_Vector* pItems = &pSelf->tItems;
    sub_0000000140786350(pItems, pItems->pFirst, pItems->pLast);
    pItems->pLast = pItems->pFirst;
}
