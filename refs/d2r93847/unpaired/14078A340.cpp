struct sub_000000014078A340_Vector
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10
};

struct sub_000000014078A340_Self
{
    char _unk0x00[0x38];
    sub_000000014078A340_Vector tItems;              // +0x38
};

void sub_00000001407866B0(sub_000000014078A340_Vector* pVector, void* pFirst, void* pLast);   // 0x00000001407866B0

// Clears the vector at +0x38: destroys [first, last), then last = first.
// 0x000000014078A340
void sub_000000014078A340(sub_000000014078A340_Self* pSelf)
{
    sub_000000014078A340_Vector* pItems = &pSelf->tItems;
    sub_00000001407866B0(pItems, pItems->pFirst, pItems->pLast);
    pItems->pLast = pItems->pFirst;
}
