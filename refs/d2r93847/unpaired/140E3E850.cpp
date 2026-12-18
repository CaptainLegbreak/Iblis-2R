struct sub_0000000140E3E850_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_0000000140E3E850_Self
{
    char _unk0x00[0x38];
    sub_0000000140E3E850_Vector tItems;              // +0x38
};

void sub_0000000140DACC60(void* pFirst, void* pLast, sub_0000000140E3E850_Vector* pVector);   // 0x0000000140DACC60

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x0000000140E3E850
void sub_0000000140E3E850(sub_0000000140E3E850_Self* pSelf)
{
    sub_0000000140E3E850_Vector* pItems = &pSelf->tItems;
    sub_0000000140DACC60(pItems->pFirst, pItems->pLast, pItems);
    pItems->pLast = pItems->pFirst;
}
