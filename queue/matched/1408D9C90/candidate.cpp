struct Object_1408B9050;
Object_1408B9050* sub_00000001408B9050(Object_1408B9050* self);   // 0x00000001408B9050
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Item_1408D9C90
{
    char aUnk00[0x1F0];

    Item_1408D9C90() { sub_00000001408B9050((Object_1408B9050*)this); }
};

struct Array_1408D9C90
{
    Item_1408D9C90* pData;              // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nCapacity;             // 0x0C
};
void sub_00000001408D27C0(Item_1408D9C90* pItems, int nNewCount, unsigned int nOldCount);   // 0x00000001408D27C0
// iblis: differs the items themselves are passed, which the other unit saw as an owner
struct TripleArray_1408DCA10;
bool sub_00000001408DCA10(TripleArray_1408DCA10* pArray, unsigned int nCount);   // 0x00000001408DCA10

// Grows or shrinks the array to nCount items, constructing items when it grows and destroying them when it shrinks;
// false when the storage cannot grow.
// 0x00000001408D9C90
bool sub_00000001408D9C90(Array_1408D9C90* pArray, unsigned int nNewCount)
{
    unsigned int nSize = pArray->nCount;
    if (nNewCount < nSize)
        sub_00000001408D27C0(pArray->pData, nNewCount, nSize);
    else if (nNewCount > nSize)
    {
        if (pArray->nCapacity == 0)
        {
            if (!sub_00000001408DCA10((TripleArray_1408DCA10*)pArray, nNewCount))
                return false;
        }
        else if (nNewCount > pArray->nCapacity)
        {
            unsigned int nNew = nNewCount == 0 ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nNew < nNewCount)
                return false;
            if (!sub_00000001408DCA10((TripleArray_1408DCA10*)pArray, nNew))
                return false;
        }
        Item_1408D9C90* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nSize - nNewCount); i < 0; ++i)
            new (&pEnd[i]) Item_1408D9C90();
    }
    pArray->nCount = nNewCount;
    return true;
}
