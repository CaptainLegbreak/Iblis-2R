#include "D2R/Allocator.h"
struct Callable_140C05750
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140C05750
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_140C05750()
    {
        Callable_140C05750* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_140C05750*)(nWord & ~1ull) : (Callable_140C05750*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_140C05750
{
    char aHeader[0x10];                     // 0x00
    Function_140C05750 tCallback;           // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the callback, then frees the object through
// the default allocator when bit 0 of the flags is set.
// 0x0000000140C05750
Object_140C05750* sub_0000000140C05750(Object_140C05750* pObject, unsigned int nFlags)
{
    pObject->tCallback.~Function_140C05750();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
