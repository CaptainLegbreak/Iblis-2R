#include <cstring>
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct AllocatorVtbl_14053D7B0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_14053D7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408B7A50
{
    char aData[36];
};

struct Vector_1408B7A50
{
    Element_1408B7A50* pFirst;             // 0x00
    Element_1408B7A50* pLast;              // 0x08
    Element_1408B7A50* pEnd;               // 0x10

    void Reserve(unsigned long long nCapacity);
};
void sub_00000001408B7A50(Vector_1408B7A50* pThis, Element_1408B7A50* pBuffer, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B7A50

inline void Vector_1408B7A50::Reserve(unsigned long long nCapacity)
{
    if (nCapacity > (unsigned long long)(pEnd - pFirst))
    {
        const unsigned long long nSize = pLast - pFirst;
        IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
        void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
        Element_1408B7A50* pNew = (Element_1408B7A50*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_1408B7A50), 4);
        memcpy(pNew, pFirst, (char*)pLast - (char*)pFirst);
        sub_00000001408B7A50(this, pNew, nSize, nCapacity);
    }
}

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* pVector, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_14089F420
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_1408B7A50 tValues;               // 0x38
};

struct Registry_14089F420
{
    Pool_14089F420& Assure();   // 0x00000001408BB360
};

// Makes room for 256 components of the type and their entities.
// 0x00000001408AF1A0
void sub_00000001408AF1A0(Registry_14089F420* pRegistry)
{
    Pool_14089F420& tPool = pRegistry->Assure();
    sub_00000001405A2EB0((Vector_1405A2EB0*)tPool.aEntities, 256);
    tPool.tValues.Reserve(256);
}
