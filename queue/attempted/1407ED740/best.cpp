#include <new>

struct Slot_1407EE3F0;
struct Span_1407EE3F0
{
    Slot_1407EE3F0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
};

// A growable array that keeps its first 4 elements inside itself.
struct SmallArray_1407EE740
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

    Slot_1407EE3F0* Data() const { return (int)nCountAndFlag < 0 ? (Slot_1407EE3F0*)tHeap.pElements : (Slot_1407EE3F0*)(((unsigned long long)aInline + 7) & ~7ull); }
    void Assign(const Span_1407EE3F0* pOther);   // 0x00000001407EE3F0

    SmallArray_1407EE740(const SmallArray_1407EE740& other)
    {
        nCountAndFlag = 0;
        Span_1407EE3F0 tSpan;
        tSpan.pData = other.Data();
        tSpan.nCount = other.nCountAndFlag & 0x7FFFFFFF;
        Assign(&tSpan);
    }
};

struct Element_1407EE6B0;
void sub_00000001407EE6B0(Element_1407EE6B0* pData, int nNewCount, unsigned int nOldCount);   // 0x00000001407EE6B0

struct TripleArray_1407EE910
{
    SmallArray_1407EE740* pData;            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    TripleArray_1407EE910& operator=(const TripleArray_1407EE910& other);
    void AssignRange(const SmallArray_1407EE740* pSource, unsigned int nNew);
};
bool sub_00000001407EE910(TripleArray_1407EE910* pArray, unsigned int nCount);   // 0x00000001407EE910

inline void TripleArray_1407EE910::AssignRange(const SmallArray_1407EE740* pSource, unsigned int nNew)
{
    if (pSource == pData)
        return;
    sub_00000001407EE6B0(reinterpret_cast<Element_1407EE6B0*>(pData), 0, nCount);
    nCount = 0;
    if (pSource && nNew) {
        if (nNew <= nCapacity || sub_00000001407EE910(this, nNew)) {
            SmallArray_1407EE740* pDest = pData;
            nCount = nNew;
            for (unsigned int i = 0; i < nNew; ++i)
                new (&pDest[i]) SmallArray_1407EE740(pSource[i]);
        }
    }
}

// 0x00000001407ED740
TripleArray_1407EE910& TripleArray_1407EE910::operator=(const TripleArray_1407EE910& other)
{
    if (this != &other)
        AssignRange(other.pData, other.nCount);
    return *this;
}
