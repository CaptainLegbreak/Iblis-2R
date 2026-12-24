#include <cstring>
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct AllocatorVtbl_1404CEF10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Registry_14066C7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140846550
{
    char aData[36];
};

struct Vector_140846550
{
    Element_140846550* pFirst;             // 0x00
    Element_140846550* pLast;              // 0x08
    Element_140846550* pEnd;               // 0x10

    void Reserve(unsigned long long nCapacity);
};
void sub_0000000140846550(Vector_140846550* pThis, Element_140846550* pBuffer, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846550

inline void Vector_140846550::Reserve(unsigned long long nCapacity)
{
    if (nCapacity > (unsigned long long)(pEnd - pFirst))
    {
        const unsigned long long nSize = pLast - pFirst;
        Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
        void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
        Element_140846550* pNew = (Element_140846550*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_140846550), 4);
        memcpy(pNew, pFirst, (char*)pLast - (char*)pFirst);
        sub_0000000140846550(this, pNew, nSize, nCapacity);
    }
}

struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* pVector, unsigned long long nCount);   // 0x0000000140534580

struct Pool_14082E020
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_140846550 tValues;               // 0x38
};

struct Registry_14082E020
{
    Pool_14082E020& Assure();   // 0x0000000140849E60
};

// Makes room for 256 components of the type and their entities.
// 0x000000014083DDA0
void sub_000000014083DDA0(Registry_14082E020* pRegistry)
{
    Pool_14082E020& tPool = pRegistry->Assure();
    sub_0000000140534580((Vector_140534580*)tPool.aEntities, 256);
    tPool.tValues.Reserve(256);
}
