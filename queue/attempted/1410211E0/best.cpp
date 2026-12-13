struct Buf { void* p; unsigned stride; unsigned count; };

struct IndexList
{
    void* p0;
    void* p8;
    unsigned* pIndices;
    unsigned nCount;
};

bool sub_0000000141028C40(Buf* b, IndexList* pList, void* p3, void* p4, unsigned nIndex);   // 0x0000000141028C40
// iblis: differs whole-program optimization passes the middle arguments through untouched
void sub_0000000141022850(Buf* b);   // 0x0000000141022850

// 0x00000001410211E0
void sub_00000001410211E0(Buf* b, IndexList* pList, void* p3, void* p4, unsigned nIndex)
{
    if (pList && pList->p0 && pList->p8 && nIndex < pList->nCount)
    {
        if (sub_0000000141028C40(b, pList, p3, p4, pList->pIndices[nIndex]))
            return;
    }
    sub_0000000141022850(b);
}
