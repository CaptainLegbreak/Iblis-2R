#include <atomic>
#include <new>

struct Counted_140775010
{
    virtual ~Counted_140775010();
    long volatile nRefs;                    // 0x08
};
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010

// A shared reference: takes a reference when copied.
struct Element_140F13910
{
    Counted_140775010* pShared;

    __forceinline Element_140F13910(const Element_140F13910& tOther) : pShared(tOther.pShared)
    {
        if (pShared)
            ++*(std::atomic<int>*)&pShared->nRefs;
    }
};

struct Array_140775090;
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

struct Array_140F13910
{
    Element_140F13910* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Assign(const Element_140F13910* pSource, unsigned int nNew)
    {
        Element_140F13910* pDest = pData;
        if (pSource != pDest)
        {
            sub_0000000140775010((Counted_140775010**)pData, 0, nCount);
            nCount = 0;
            if (pSource && nNew)
            {
                if (nNew <= nCapacity || sub_0000000140775090((Array_140775090*)this, nNew))
                {
                    pDest = pData;
                    nCount = nNew;
                    int i = 0;
                    if (i < nNew)
                    {
                        int n = 0;
                        do
                        {
                            Element_140F13910* p = pDest + n;
                            if (p)
                                new (p) Element_140F13910(pSource[n]);
                            ++n;
                        } while (n < nNew);
                    }
                    if ((int)nNew)              // non-original: one more use of the count, which leaves no code
                        for (int nOnce = 1; nOnce; --nOnce) {}
                }
            }
        }
    }

    __forceinline Array_140F13910(const Array_140F13910& tOther) : pData(nullptr), nCount(0), nCapacity(0) { if ((int)(long long)(tOther.nCount)) { for (int nOnce = 1; nOnce; --nOnce) {} } Assign(tOther.pData, tOther.nCount); }
};

struct Object_140F13910
{
    Element_140F13910 tHead;                       // 0x00
    Array_140F13910 tArray;                        // 0x08

    Object_140F13910(const Object_140F13910& tOther);
};

// Copy constructor: a shared reference and an array of them; every copy takes a reference.
// 0x0000000140F13910
Object_140F13910::Object_140F13910(const Object_140F13910& tOther) : tHead(tOther.tHead), tArray(tOther.tArray)
{
}

