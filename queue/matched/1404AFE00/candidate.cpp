// Appends one zeroed 64-byte element to a vector, growing it by half (at least one) first when it is full.
using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original allocator-slot physical ABI model, canonical accessor retained.
static inline void*Allocate(U64 bytes){auto a=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());auto fn=a->table->allocate;return fn(a,bytes,16);}static inline void Free(void*data){auto a=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());a->table->free(a,data);}

struct Element_1404AFE00
{
    U64 aWords[8];
};

struct Vector_1404AFE00
{
    Element_1404AFE00* pData;             // 0x00
    U64 nSize;                            // 0x08
    U64 nCapacity : 63;                   // 0x10
    U64 bFixed : 1;                       //      set: pData is storage the vector does not own

    Element_1404AFE00* sub_00000001404AFE00();
};

// 0x00000001404AFE00
Element_1404AFE00* Vector_1404AFE00::sub_00000001404AFE00()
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
            Element_1404AFE00* pNew = (Element_1404AFE00*)Allocate(nNew * sizeof(Element_1404AFE00));
            Element_1404AFE00* pOut = pNew;
            Element_1404AFE00* pEnd = pData + nSize;
            for (Element_1404AFE00* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed)
                Free(pData);
            pData = pNew;
            bFixed = 0;
        }
    }
    Element_1404AFE00* pItem = pData + nSize;
    *pItem = Element_1404AFE00();
    ++nSize;
    return pItem;
}
