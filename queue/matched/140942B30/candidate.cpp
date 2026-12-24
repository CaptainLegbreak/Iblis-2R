// iblis: std:c++17
#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_140942B30
{
    virtual ~RefCount_140942B30();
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
struct SharedPtr_140942B30
{
    void* pObject;                          // 0x00
    RefCount_140942B30* pCount;                     // 0x08

    __forceinline SharedPtr_140942B30() : pObject(nullptr), pCount(nullptr) {}
    __forceinline void Reset()
    {
        RefCount_140942B30* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline void Swap(SharedPtr_140942B30& t) { void* o = pObject; RefCount_140942B30* c = pCount; pObject = t.pObject; pCount = t.pCount; t.pObject = o; t.pCount = c; }
    __forceinline void Reset2() { SharedPtr_140942B30 t; Swap(t); }
    __forceinline void Reset3() { SharedPtr_140942B30 t; t.Swap(*this); }
    __forceinline SharedPtr_140942B30(const SharedPtr_140942B30& t);
    __forceinline SharedPtr_140942B30& operator=(SharedPtr_140942B30&& t) { RefCount_140942B30* o = pCount; pObject = t.pObject; pCount = t.pCount; t.pObject = nullptr; t.pCount = nullptr; if (o) o->Release(); return *this; }
    __forceinline SharedPtr_140942B30& operator=(decltype(nullptr)) { Reset2(); return *this; }
    __forceinline ~SharedPtr_140942B30()  { RefCount_140942B30* p = pCount; if (p) p->Release(); } 
};

struct __declspec(novtable) SecondBase_140942B30
{
    virtual ~SecondBase_140942B30() {}
};
struct Object_140790C90
{
    virtual ~Object_140790C90();   // 0x0000000140790C90
    char unk0x008[8];
};
struct Object_140942B30 : Object_140790C90, SecondBase_140942B30
{
    char unk0x018[0x20];
    SharedPtr_140942B30 tShared;            // 0x38
    void* p48;                              // 0x48

    Object_140942B30();
    ~Object_140942B30() override { p48 = nullptr; tShared = SharedPtr_140942B30(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140942B30::Object_140942B30()
{
}

// 0x0000000140942B30 thunk vdtor:Object_140942B30
