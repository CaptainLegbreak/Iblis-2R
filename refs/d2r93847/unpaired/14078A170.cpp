struct sub_000000014078A170_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_000000014078A170_Self
{
    char _unk0x00[0x38];
    sub_000000014078A170_Vector tItems;              // +0x38
};

void sub_00000001406D1630(void* pFirst, void* pLast, sub_000000014078A170_Vector* pVector);   // 0x00000001406D1630

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x000000014078A170
void sub_000000014078A170(sub_000000014078A170_Self* pSelf)
{
    sub_000000014078A170_Vector* pItems = &pSelf->tItems;
    sub_00000001406D1630(pItems->pFirst, pItems->pLast, pItems);
    pItems->pLast = pItems->pFirst;
}
