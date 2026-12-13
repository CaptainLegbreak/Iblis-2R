struct Buf { void* p; unsigned stride; unsigned count; };

struct IndexList
{
    void* p0;
    void* p8;
    unsigned* pIndices;
    unsigned nCount;
};

bool sub_0000000141028DE0(Buf* b, IndexList* pList, void* p3, void* p4, unsigned nIndex);   // 0x0000000141028DE0
// iblis: differs whole-program optimization passes the middle arguments through untouched
void sub_0000000141024780(Buf* b);   // 0x0000000141024780

// 0x0000000141021D70
void sub_0000000141021D70(Buf* b, IndexList* pList, void* p3, void* p4, unsigned nIndex)
{
    if (pList && pList->p0 && pList->p8 && nIndex < pList->nCount)
    {
        if (sub_0000000141028DE0(b, pList, p3, p4, pList->pIndices[nIndex]))
            return;
    }
    sub_0000000141024780(b);
}
