struct Object_14092A620;
Object_14092A620* sub_000000014092A620(Object_14092A620* self);   // 0x000000014092A620
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Item_14094B5C0
{
    char aUnk00[0x1F0];

    Item_14094B5C0() { sub_000000014092A620((Object_14092A620*)this); }
};

struct Array_14094B5C0
{
    Item_14094B5C0* pData;              // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nCapacity;             // 0x0C
};
void sub_00000001409440F0(Item_14094B5C0* pItems, int nNewCount, unsigned int nOldCount);   // 0x00000001409440F0
// iblis: differs the items themselves are passed, which the other unit saw as an owner
struct TripleArray_14094E340;
bool sub_000000014094E340(TripleArray_14094E340* pArray, unsigned int nCount);   // 0x000000014094E340

// Grows or shrinks the array to nCount items, constructing items when it grows and destroying them when it shrinks;
// false when the storage cannot grow.
// 0x000000014094B5C0
bool sub_000000014094B5C0(Array_14094B5C0* pArray, unsigned int nNewCount)
{
    unsigned int nSize = pArray->nCount;
    if (nNewCount < nSize)
        sub_00000001409440F0(pArray->pData, nNewCount, nSize);
    else if (nNewCount > nSize)
    {
        if (pArray->nCapacity == 0)
        {
            if (!sub_000000014094E340((TripleArray_14094E340*)pArray, nNewCount))
                return false;
        }
        else if (nNewCount > pArray->nCapacity)
        {
            unsigned int nNew = nNewCount == 0 ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nNew < nNewCount)
                return false;
            if (!sub_000000014094E340((TripleArray_14094E340*)pArray, nNew))
                return false;
        }
        Item_14094B5C0* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nSize - nNewCount); i < 0; ++i)
            new (&pEnd[i]) Item_14094B5C0();
    }
    pArray->nCount = nNewCount;
    return true;
}
