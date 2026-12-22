struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Callable_140D649A0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140D649A0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_140D649A0()
    {
        Callable_140D649A0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_140D649A0*)(nWord & ~1ull) : (Callable_140D649A0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

#include <atomic>

// A shared object's reference counts (MSVC's _Ref_count_base shape).
struct Control_140D649A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void Delete();
    std::atomic<long> nStrong;      // 0x08
    std::atomic<long> nWeak;        // 0x0C

    void DecWeak()
    {
        if (nWeak.fetch_sub(1) - 1 == 0)
            Delete();
    }
    void DecRef()
    {
        if (nStrong.fetch_sub(1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct Ref_140D649A0
{
    void* pObject;                  // 0x00
    Control_140D649A0* pControl;    // 0x08

    ~Ref_140D649A0()
    {
        if (pControl)
            pControl->DecRef();
    }
};

struct Object_140D649A0
{
    char aHeader[0x10];                     // 0x00
    Ref_140D649A0 tShared;                  // 0x10
    char a20[0x10];                         // 0x20
    Function_140D649A0 tFirst;              // 0x30
    char a40[0x28];                         // 0x40
    Function_140D649A0 tSecond;             // 0x68
};

// Scalar deleting destructor (compiler-made in the original): destroys both callbacks and the shared reference, then
// frees the object through the default allocator when bit 0 of the flags is set.
// 0x0000000140D649A0
Object_140D649A0* sub_0000000140D649A0(Object_140D649A0* pObject, unsigned int nFlags)
{
    pObject->~Object_140D649A0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
