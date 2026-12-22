// Appends one zeroed 0x38-byte element to a vector, growing it by half (at least one) first when it is full.
#include <string.h>
using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original allocator-slot physical ABI model, canonical accessor retained.
static inline void*Allocate(U64 bytes){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto fn=a->table->allocate;return fn(a,bytes,16);}static inline void Free(void*data){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());a->table->free(a,data);}

struct Element_1408B4BC0
{
    U64 aWords[7];
};

struct Vector_1408B4BC0
{
    Element_1408B4BC0* pData;             // 0x00
    U64 nSize;                            // 0x08
    U64 nCapacity : 63;                   // 0x10
    U64 bFixed : 1;                       //      set: pData is storage the vector does not own

    Element_1408B4BC0* sub_00000001408B4BC0();
};

// 0x00000001408B4BC0
Element_1408B4BC0* Vector_1408B4BC0::sub_00000001408B4BC0()
{
    if (nSize == nCapacity)
    {
        U64 nCount = nCapacity + 1;
        if (nCount > nCapacity)
        {
            U64 nNew = nCapacity + nCapacity / 2;
            if (nNew < nCount)
                nNew = nCount;
            nCapacity = nNew;
            Element_1408B4BC0* pNew = (Element_1408B4BC0*)Allocate(nNew * sizeof(Element_1408B4BC0));
            Element_1408B4BC0* pOut = pNew;
            Element_1408B4BC0* pEnd = pData + nSize;
            for (Element_1408B4BC0* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed)
                Free(pData);
            pData = pNew;
            bFixed = 0;
        }
    }
    Element_1408B4BC0* pItem = pData + nSize;
    memset(pItem, 0, sizeof(Element_1408B4BC0));
    ++nSize;
    return pItem;
}
