#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_14143A190
{
    virtual ~RefCount_14143A190();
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
struct SharedPtr_14143A190
{
    void* pObject;                          // 0x00
    RefCount_14143A190* pCount;                     // 0x08

    __forceinline ~SharedPtr_14143A190() { if (pCount) pCount->Release(); }
};

// The functions a system library gives, looked up at run time.
struct Api_14143A190
{
    void* aUnused0[4];
    void (*pfnClear)(void* pValue);         // 0x20
    void* aUnused1[4];
    void (*pfnRelease)(void* pValue);       // 0x48
};
struct Library_14143CEE0
{
    void* hModule;                          // 0x00
    Api_14143A190* pApi;                    // 0x08
};
Library_14143CEE0* sub_000000014143CEE0();   // 0x000000014143CEE0

struct Handle_14143A190
{
    void* p0;                               // 0x00
    void* p1;                               // 0x08
};
struct Value_14143A190
{
    void* p0;                               // 0x00
    void* p1;                               // 0x08

    __forceinline ~Value_14143A190() { sub_000000014143CEE0()->pApi->pfnClear(this); }
};

struct Object_141439B10
{
    virtual ~Object_141439B10();   // 0x0000000141439B10
    char unk0x008[0x20];
};
struct Object_14143A190 : Object_141439B10
{
    SharedPtr_14143A190 t028;               // 0x28
    char unk0x038[8];
    Value_14143A190 t040;                   // 0x40
    Handle_14143A190 t050;                  // 0x50

    Object_14143A190();
    ~Object_14143A190() override { Close(); }
    __forceinline void Close()
    {
        if (t050.p0 || t050.p1)
        {
            Library_14143CEE0* p = sub_000000014143CEE0();
            p->pApi->pfnRelease(&t050);
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14143A190::Object_14143A190() {}

// 0x000000014143A190 thunk vdtor:Object_14143A190
