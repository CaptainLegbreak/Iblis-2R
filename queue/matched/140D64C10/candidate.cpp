// non-original: D2R/Allocator.h copied here with g_pAllocator of internal linkage, which tells the compiler what
// link-time code generation knew: that no pointer reaches it.
// The game's allocator interface. Every operator new and delete goes through the current allocator; the first use
// installs the default one, which takes aligned blocks from the C runtime heap. Proved by 0x00000001405B4DA0
// (operator delete) with the vtables at 0x0000000141788AB8 (DefaultAllocator) and 0x000000014173CBA8 (IAllocator),
// whose slot 0 is the compiler-made deleting destructor at 0x000000014064AC10.
#include <new>

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

struct IAllocator
{
    virtual ~IAllocator() {}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;    // the default allocator returns 0; no caller proves what it means yet
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
};

struct DefaultAllocator : IAllocator
{
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140BBCFD0
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140BBD020
    int Slot3() override;                                                          // 0x0000000140087430
    void Free(void* pMemory) override;                                             // 0x0000000140BBD100
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140BBD110
};

extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
static IAllocator* g_pAllocator;              // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}

// Sized delete, which the compiler calls from deleting destructors. The image has no out-of-line copy: LTCG
// inlined it everywhere, so a unit's copy is never compared. It checks for null like the unsized one
// (0x1405B4DA0): the check shows where a deleting destructor calls an out-of-line destructor (0x14006BA10), and
// folds away where an inline destructor has stored through the pointer first.
void operator delete(void* pMemory, size_t nSize) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_140D64C10
{
    virtual ~RefCount_140D64C10();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                Delete();
        }
    }
};
struct SharedPtr_140D64C10
{
    void* pObject;                          // 0x00
    RefCount_140D64C10* pCount;                     // 0x08

    __forceinline ~SharedPtr_140D64C10() { RefCount_140D64C10* p = pCount; if (p) { if (p->nUses.fetch_sub(1) == 1) { DestroyAll(p); } } }
    __declspec(noinline) static void Never();
    __forceinline static void DestroyAll(RefCount_140D64C10*& r) { r->Destroy(); if (r->nWeaks.fetch_sub(1) - 1 == 0) r->Delete(); }
};

struct Held_140064BE0
{
    virtual void Destroy(int nFlags);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_140D64C10
{
    union { Tagged14005F1C0 tTagged; char aAll[0x38]; };

    __forceinline Held_140064BE0* Heap() const { return (Held_140064BE0*)(tTagged.nValue & ~1ull); }
    __forceinline ~Function_140D64C10() { Held_140064BE0* p = tTagged.bHeap ? Heap() : (Held_140064BE0*)aAll; if (p) { p->Destroy(0); sub_000000014005F1C0(&tTagged); } }
};
struct Object_140D64C10
{
    char unk0x000[0x10];
    SharedPtr_140D64C10 t010;               // 0x10
    char unk0x020[0x10];
    Function_140D64C10 t030;                // 0x30
    Function_140D64C10 t068;                // 0x68
    Function_140D64C10 t0A0;                // 0xA0

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_140D64C10(Object_140D64C10* pObject)
{
    delete pObject;
}

// 0x0000000140D64C10 thunk vdtor:Object_140D64C10
