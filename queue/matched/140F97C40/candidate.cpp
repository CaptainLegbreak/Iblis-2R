#include <atomic>
#include <new>

struct Counted_1407E6130
{
    virtual ~Counted_1407E6130();
    long volatile nRefs;                    // 0x08
};
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130

// A shared reference: takes a reference when copied.
struct Element_140F97C40
{
    Counted_1407E6130* pShared;

    __forceinline Element_140F97C40(const Element_140F97C40& tOther) : pShared(tOther.pShared)
    {
        if (pShared)
            ++*(std::atomic<int>*)&pShared->nRefs;
    }
};

struct Array_1407E61B0;
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

struct Array_140F97C40
{
    Element_140F97C40* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Assign(const Element_140F97C40* pSource, unsigned int nNew)
    {
        Element_140F97C40* pDest = pData;
        if (pSource != pDest)
        {
            sub_00000001407E6130((Counted_1407E6130**)pData, 0, nCount);
            nCount = 0;
            if (pSource && nNew)
            {
                if (nNew <= nCapacity || sub_00000001407E61B0((Array_1407E61B0*)this, nNew))
                {
                    pDest = pData;
                    nCount = nNew;
                    int i = 0;
                    if (i < nNew)
                    {
                        int n = 0;
                        do
                        {
                            Element_140F97C40* p = pDest + n;
                            if (p)
                                new (p) Element_140F97C40(pSource[n]);
                            ++n;
                        } while (n < nNew);
                    }
                    if ((int)nNew)              // non-original: one more use of the count, which leaves no code
                        for (int nOnce = 1; nOnce; --nOnce) {}
                }
            }
        }
    }

    __forceinline Array_140F97C40(const Array_140F97C40& tOther) : pData(nullptr), nCount(0), nCapacity(0) { if ((int)(long long)(tOther.nCount)) { for (int nOnce = 1; nOnce; --nOnce) {} } Assign(tOther.pData, tOther.nCount); }
};

struct Object_140F97C40
{
    Element_140F97C40 tHead;                       // 0x00
    Array_140F97C40 tArray;                        // 0x08

    Object_140F97C40(const Object_140F97C40& tOther);
};

// Copy constructor: a shared reference and an array of them; every copy takes a reference.
// 0x0000000140F97C40
Object_140F97C40::Object_140F97C40(const Object_140F97C40& tOther) : tHead(tOther.tHead), tArray(tOther.tArray)
{
}

