#include <new>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_14077D2D0
{
    void* pVtbl;
    volatile long nRefs;                    // 0x08
};

struct Slot_14077D2D0
{
    Shared_14077D2D0* pShared;              // 0x00
    int n08;                                // 0x08

    Slot_14077D2D0(const Slot_14077D2D0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
        n08 = other.n08;
    }
};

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

    Slot_14077D2D0* Data()
    {
        Slot_14077D2D0* pSlots = (int)nCountAndFlag < 0 ? (Slot_14077D2D0*)tHeap.pElements : (Slot_14077D2D0*)(((unsigned long long)aInline + 7) & ~7ull);
        return pSlots;
    }
    bool sub_000000014077D620(unsigned int nNew);   // 0x000000014077D620
    void SetCount(unsigned int n) { nCountAndFlag = (nCountAndFlag & 0x80000000) | n; }
    void Assign(const Span_14077D2D0* pOther);   // 0x000000014077D2D0
};


struct Block_140ED0230
{
    float aValues[4];
};
struct Object_140ED0230
{
    int aHeader[4];                         // 0x00
    Block_140ED0230 aBlocks[3];             // 0x10
    SmallArray_14077D620 tFirst;            // 0x40
    SmallArray_14077D620 tSecond;           // 0x90

    Object_140ED0230(const Object_140ED0230& other);
};

inline void CopyInto_140ED0230(SmallArray_14077D620& tTo, const SmallArray_14077D620& tFrom)
{
    tTo.nCountAndFlag = 0;
    unsigned int nCount = tFrom.nCountAndFlag & 0x7FFFFFFF;
    Span_14077D2D0 tSpan;
    tSpan.pData = ((SmallArray_14077D620&)tFrom).Data();
    tSpan.nCount = nCount;
    tTo.Assign(&tSpan);
}

// Copy constructor: the header, the three blocks and both slot arrays.
// 0x0000000140ED0230
Object_140ED0230::Object_140ED0230(const Object_140ED0230& other)
{
    aHeader[0] = other.aHeader[0];
    aHeader[1] = other.aHeader[1];
    aHeader[2] = other.aHeader[2];
    aHeader[3] = other.aHeader[3];
    aBlocks[0] = other.aBlocks[0];
    aBlocks[1] = other.aBlocks[1];
    aBlocks[2] = other.aBlocks[2];
    CopyInto_140ED0230(tFirst, other.tFirst);
    CopyInto_140ED0230(tSecond, other.tSecond);
}
