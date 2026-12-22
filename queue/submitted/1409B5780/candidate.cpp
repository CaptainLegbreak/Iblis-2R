// iblis: std:c++17
#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1409B5780
{
    virtual ~RefCount_1409B5780();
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
struct SharedPtr_1409B5780
{
    void* pObject;                          // 0x00
    RefCount_1409B5780* pCount;                     // 0x08

    __forceinline SharedPtr_1409B5780() : pObject(nullptr), pCount(nullptr) {}
    __forceinline void Reset()
    {
        RefCount_1409B5780* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline void Swap(SharedPtr_1409B5780& t) { void* o = pObject; RefCount_1409B5780* c = pCount; pObject = t.pObject; pCount = t.pCount; t.pObject = o; t.pCount = c; }
    __forceinline void Reset2() { SharedPtr_1409B5780 t; Swap(t); }
    __forceinline void Reset3() { SharedPtr_1409B5780 t; t.Swap(*this); }
    __forceinline SharedPtr_1409B5780(const SharedPtr_1409B5780& t);
    __forceinline SharedPtr_1409B5780& operator=(SharedPtr_1409B5780&& t) { RefCount_1409B5780* o = pCount; pObject = t.pObject; pCount = t.pCount; t.pObject = nullptr; t.pCount = nullptr; if (o) o->Release(); return *this; }
    __forceinline SharedPtr_1409B5780& operator=(decltype(nullptr)) { Reset2(); return *this; }
    __forceinline ~SharedPtr_1409B5780()  { RefCount_1409B5780* p = pCount; if (p) p->Release(); } 
};

struct __declspec(novtable) SecondBase_1409B5780
{
    virtual ~SecondBase_1409B5780() {}
};
struct Object_140801DB0
{
    virtual ~Object_140801DB0();   // 0x0000000140801DB0
    char unk0x008[8];
};
struct Object_1409B5780 : Object_140801DB0, SecondBase_1409B5780
{
    char unk0x018[0x20];
    SharedPtr_1409B5780 tShared;            // 0x38
    void* p48;                              // 0x48

    Object_1409B5780();
    ~Object_1409B5780() override { p48 = nullptr; tShared = SharedPtr_1409B5780(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1409B5780::Object_1409B5780()
{
}

// 0x00000001409B5780 thunk vdtor:Object_1409B5780
