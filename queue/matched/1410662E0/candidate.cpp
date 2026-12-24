#include "D2R/Allocator.h"
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_1410662E0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_1410662E0* pHeld = pTagged->bHeap ? (Held_1410662E0*)(pTagged->nValue & ~1ull) : (Held_1410662E0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A repeated field's storage: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_1410662E0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor.
inline void DestroyRepeated(Repeated_1410662E0* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

struct Object_1402D9CC0
{
    ~Object_1402D9CC0();       // 0x00000001402D9CC0
};

struct Object_1410662E0
{
    Repeated_1410662E0 tRepeated00;   // 0x000
    char aPad18[0x10];
    Repeated_1410662E0 tRepeated28;   // 0x028
    char aPad40[0x18];
    char aMember58[0xA0];             // 0x058
    Tagged14005F1C0 tTaggedF8;        // 0x0F8
    char aPad100[0x20];
    Tagged14005F1C0 tTagged120;       // 0x120
};

// Deletes the message an owner holds: the held object in each tagged slot, the member at 0x58, the storage of each repeated
// field, then the message.
// 0x00000001410662E0
void sub_00000001410662E0(Object_1410662E0** ppMessage)
{
    Object_1410662E0* pThis = *ppMessage;
    if (!pThis)
        return;
    DestroyHeld(&pThis->tTagged120);
    DestroyHeld(&pThis->tTaggedF8);
    ((Object_1402D9CC0*)pThis->aMember58)->~Object_1402D9CC0();
    DestroyRepeated(&pThis->tRepeated28);
    DestroyRepeated(&pThis->tRepeated00);
    GetAllocator()->Free(pThis);
}
