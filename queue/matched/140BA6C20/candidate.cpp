#include "D2R/Allocator.h"
// Scalar deleting destructor: frees the string at +0x58, destroys the member at +0x18, then frees the object through
// the default allocator when bit 0 of the flags is set.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140BA6C20
{
    void* pData;                // 0x00
    void* pUnk08;               // 0x08
    long long nCapacity;        // 0x10, negative when the data is not owned
};

// The string's destructor, inlined.
__forceinline void String_Destroy(String_140BA6C20* pString)
{
    if (pString->nCapacity >= 0)
    {
        void* pData = pString->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

struct Object_140BA6C20
{
    const void* pVtbl;                          // 0x00
    char aUnk08[0x10];                          // 0x08
    char tMember[0x40];                         // 0x18, a tagged slot
    String_140BA6C20 tString;                   // 0x58
};

extern const char g_00000001416A0550[];   // 0x00000001416A0550
struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

// 0x0000000140BA6C20
Object_140BA6C20* sub_0000000140BA6C20(Object_140BA6C20* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416A0550;
    String_Destroy(&pObject->tString);
    sub_000000014007E4D0((TaggedSlot14007E4D0*)pObject->tMember);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
