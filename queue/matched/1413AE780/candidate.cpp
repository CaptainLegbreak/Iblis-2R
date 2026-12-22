// A compiler-made scalar deleting destructor with an inline destructor: two strings freed through the shared
// allocator, then a shared reference released.
#include "D2R/Allocator.h"
#include <atomic>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Text_1413AE780
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, negative while pData is the local buffer
    char aBuffer[16];               // 0x18

    Text_1413AE780();
    ~Text_1413AE780()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A shared object's reference counts (MSVC's _Ref_count_base shape).
struct Control_1413AE780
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

struct Ref_1413AE780
{
    void* pObject;                  // 0x00
    Control_1413AE780* pControl;    // 0x08

    ~Ref_1413AE780()
    {
        if (pControl)
            pControl->DecRef();
    }
};

struct Object_1413AE780
{
    char unk08[8];                  // 0x08
    Ref_1413AE780 tRef;             // 0x10
    Text_1413AE780 tFirst;          // 0x20
    char unk48[0x10];               // 0x48
    Text_1413AE780 tSecond;         // 0x58

    Object_1413AE780();
    virtual ~Object_1413AE780() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1413AE780::Object_1413AE780() {}

// 0x00000001413AE780 thunk vdtor:Object_1413AE780
