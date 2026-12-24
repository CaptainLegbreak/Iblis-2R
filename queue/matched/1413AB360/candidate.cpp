#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1413AB360
{
    virtual ~RefCount_1413AB360();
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
struct SharedPtr_1413AB360
{
    void* pObject;                          // 0x00
    RefCount_1413AB360* pCount;                     // 0x08

    __forceinline ~SharedPtr_1413AB360() { if (pCount) pCount->Release(); }
};

// The functions a system library gives, looked up at run time.
struct Api_1413AB360
{
    void* aUnused0[4];
    void (*pfnClear)(void* pValue);         // 0x20
    void* aUnused1[4];
    void (*pfnRelease)(void* pValue);       // 0x48
};
struct Library_1413AE050
{
    void* hModule;                          // 0x00
    Api_1413AB360* pApi;                    // 0x08
};
Library_1413AE050* sub_00000001413AE050();   // 0x00000001413AE050

struct Handle_1413AB360
{
    void* p0;                               // 0x00
    void* p1;                               // 0x08
};
struct Value_1413AB360
{
    void* p0;                               // 0x00
    void* p1;                               // 0x08

    __forceinline ~Value_1413AB360() { sub_00000001413AE050()->pApi->pfnClear(this); }
};

struct Object_1413AACE0
{
    virtual ~Object_1413AACE0();   // 0x00000001413AACE0
    char unk0x008[0x20];
};
struct Object_1413AB360 : Object_1413AACE0
{
    SharedPtr_1413AB360 t028;               // 0x28
    char unk0x038[8];
    Value_1413AB360 t040;                   // 0x40
    Handle_1413AB360 t050;                  // 0x50

    Object_1413AB360();
    ~Object_1413AB360() override { Close(); }
    __forceinline void Close()
    {
        if (t050.p0 || t050.p1)
        {
            Library_1413AE050* p = sub_00000001413AE050();
            p->pApi->pfnRelease(&t050);
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1413AB360::Object_1413AB360() {}

// 0x00000001413AB360 thunk vdtor:Object_1413AB360
