struct sub_000000014078A140_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_000000014078A140_Self
{
    char _unk0x00[0x38];
    sub_000000014078A140_Vector tItems;              // +0x38
};

void sub_0000000140786640(sub_000000014078A140_Vector* pVector, void* pFirst, void* pLast);   // 0x0000000140786640

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x000000014078A140
void sub_000000014078A140(sub_000000014078A140_Self* pSelf)
{
    sub_000000014078A140_Vector* pItems = &pSelf->tItems;
    sub_0000000140786640(pItems, pItems->pFirst, pItems->pLast);
    pItems->pLast = pItems->pFirst;
}
