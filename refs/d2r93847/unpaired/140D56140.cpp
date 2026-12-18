struct sub_0000000140D56140_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_0000000140D56140_Self
{
    char _unk0x00[0x38];
    sub_0000000140D56140_Vector tItems;              // +0x38
};

void sub_0000000140D37800(void* pFirst, void* pLast, sub_0000000140D56140_Vector* pVector);   // 0x0000000140D37800

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x0000000140D56140
void sub_0000000140D56140(sub_0000000140D56140_Self* pSelf)
{
    sub_0000000140D56140_Vector* pItems = &pSelf->tItems;
    sub_0000000140D37800(pItems->pFirst, pItems->pLast, pItems);
    pItems->pLast = pItems->pFirst;
}
