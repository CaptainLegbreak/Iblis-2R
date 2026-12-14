struct Element_140597360
{
    void* pData;            // 0x00
    unsigned long long nCount;
    long long nCapacity;    // 0x10, negative: storage not owned
    char _unk0x18[0x10];
};

void sub_000000014024D5D0(Element_140597360* pThis, Element_140597360* pOther);   // 0x000000014024D5D0
// iblis: differs the copy-assign helper is shared by several small-array element types
void sub_0000000140597360(Element_140597360* pFirst, Element_140597360* pLast);   // 0x0000000140597360

struct Backout_140710380
{
    Element_140597360* pFirst;
    Element_140597360* pLast;

    ~Backout_140710380() { sub_0000000140597360(pFirst, pLast); }

    void EmplaceBack(Element_140597360* pSource)
    {
        pLast->nCount = 0;
        pLast->pData = pLast->_unk0x18;
        pLast->nCapacity = (long long)0x8000000000000004ULL;
        sub_000000014024D5D0(pLast, pSource);
        ++pLast;
    }

    Element_140597360* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Copy-constructs [pFirst, pLast) into raw storage at pDest; each element starts with its inline buffer.
// 0x0000000140710380
Element_140597360* sub_0000000140710380(void* pAllocator, Element_140597360* pFirst, Element_140597360* pLast, Element_140597360* pDest)
{
    Backout_140710380 tBackout = { pDest, pDest };
    if (pFirst != pLast)
    {
        long long nOffset = (char*)pFirst - (char*)pDest;
        do
        {
            tBackout.EmplaceBack((Element_140597360*)&((char*)tBackout.pLast)[nOffset]);
        } while ((Element_140597360*)(nOffset + (char*)tBackout.pLast) != pLast);
    }
    return tBackout.Release();
}
