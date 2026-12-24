#include <intrin.h>
#include <new>

struct IAllocator_140AB7120
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A slot owning an object; its destructor waits until nothing is using it.
struct Slot_140AB7120
{
    void* pObject;                      // 0x00
    void* volatile pBusy;               // 0x08
    unsigned long long nValue;          // 0x10

    Slot_140AB7120(Slot_140AB7120&& tOther) : pObject(tOther.Release()), pBusy(nullptr), nValue(0) {}
    void* Release()
    {
        void* p = pObject;
        pObject = nullptr;
        return p;
    }
    ~Slot_140AB7120()
    {
        while (pBusy)
            _mm_pause();
    }
};

struct Vector_140AB7120
{
    IAllocator_140AB7120* pAllocator;   // 0x00
    Slot_140AB7120* pData;              // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14

    void Reserve(unsigned int nRequired);
};

// Grows the storage to at least nRequired slots (by half again at least, and never under 8).
// 0x0000000140AB7120
void Vector_140AB7120::Reserve(unsigned int nRequired)
{
    if (nRequired <= nCapacity)
        return;
    unsigned int nNewCapacity = nCapacity + (nCapacity >> 1);
    if (nRequired > nNewCapacity)
        nNewCapacity = nRequired;
    if (nNewCapacity < 8)
        nNewCapacity = 8;
    Slot_140AB7120* pNew = (Slot_140AB7120*)pAllocator->Allocate(nNewCapacity * sizeof(Slot_140AB7120), 8);
    Slot_140AB7120* pSource = pData;
    for (Slot_140AB7120* pDest = pNew, *pEnd = pNew + nSize; pDest < pEnd; ++pDest, ++pSource)
        new (pDest) Slot_140AB7120(static_cast<Slot_140AB7120&&>(*pSource));
    for (Slot_140AB7120* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
        p->~Slot_140AB7120();
    pAllocator->Free(pData);
    pData = pNew;
    nCapacity = nNewCapacity;
}
