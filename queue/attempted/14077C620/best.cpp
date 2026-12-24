#include <new>

struct Slot_14077D2D0;
struct Span_14077D2D0
{
    Slot_14077D2D0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
};

// A growable array that keeps its first 4 elements inside itself.
struct SmallArray_14077D620
{
    struct Element
    {
        unsigned char aData[0x10];
    };
    struct Heap
    {
        Element* pElements;                 // 0x08
        unsigned int nCapacity;             // 0x10
    };
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[4 * sizeof(Element) + 7];
    };

    Slot_14077D2D0* Data() const { return (int)nCountAndFlag < 0 ? (Slot_14077D2D0*)tHeap.pElements : (Slot_14077D2D0*)(((unsigned long long)aInline + 7) & ~7ull); }
    void Assign(const Span_14077D2D0* pOther);   // 0x000000014077D2D0

    SmallArray_14077D620(const SmallArray_14077D620& other)
    {
        nCountAndFlag = 0;
        Span_14077D2D0 tSpan;
        tSpan.pData = other.Data();
        tSpan.nCount = other.nCountAndFlag & 0x7FFFFFFF;
        Assign(&tSpan);
    }
};

struct Element_14077D590;
void sub_000000014077D590(Element_14077D590* pData, int nNewCount, unsigned int nOldCount);   // 0x000000014077D590

struct TripleArray_14077D7F0
{
    SmallArray_14077D620* pData;            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    TripleArray_14077D7F0& operator=(const TripleArray_14077D7F0& other);
    void AssignRange(const SmallArray_14077D620* pSource, unsigned int nNew);
};
bool sub_000000014077D7F0(TripleArray_14077D7F0* pArray, unsigned int nCount);   // 0x000000014077D7F0

inline void TripleArray_14077D7F0::AssignRange(const SmallArray_14077D620* pSource, unsigned int nNew)
{
    if (pSource == pData)
        return;
    sub_000000014077D590(reinterpret_cast<Element_14077D590*>(pData), 0, nCount);
    nCount = 0;
    if (pSource && nNew) {
        if (nNew <= nCapacity || sub_000000014077D7F0(this, nNew)) {
            SmallArray_14077D620* pDest = pData;
            nCount = nNew;
            for (unsigned int i = 0; i < nNew; ++i)
                new (&pDest[i]) SmallArray_14077D620(pSource[i]);
        }
    }
}

// 0x000000014077C620
TripleArray_14077D7F0& TripleArray_14077D7F0::operator=(const TripleArray_14077D7F0& other)
{
    if (this != &other)
        AssignRange(other.pData, other.nCount);
    return *this;
}
