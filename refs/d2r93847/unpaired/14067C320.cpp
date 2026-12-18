struct sub_000000014067C320_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_000000014067C320_Self
{
    char _unk0x00[0x38];
    sub_000000014067C320_Vector tItems;              // +0x38
};

void sub_000000014067BC10(sub_000000014067C320_Vector* pVector, void* pFirst, void* pLast);   // 0x000000014067BC10

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x000000014067C320
void sub_000000014067C320(sub_000000014067C320_Self* pSelf)
{
    sub_000000014067C320_Vector* pItems = &pSelf->tItems;
    sub_000000014067BC10(pItems, pItems->pFirst, pItems->pLast);
    pItems->pLast = pItems->pFirst;
}
