#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Vector_1412E0420
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1412E0420()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Registry_1412D66C0;
void sub_00000001412D66C0(Registry_1412D66C0* pThis, unsigned long long nKey);   // 0x00000001412D66C0
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0

struct MemberA_1412E0420
{
    char data[0x20];

    __forceinline ~MemberA_1412E0420() { Member_14006EFD0((D2BucketTable*)this); }
};
struct MemberB_1412E0420
{
    char data[0x20];

    __forceinline ~MemberB_1412E0420() { sub_00000001404D6EC0((Map_1404D6EC0*)this); }
};

struct Host_1412E0420
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual void Vf6();
    virtual void Vf7();
    virtual void Remove(int nId);           // slot 8
};
// Registered with its host under an id until it is destroyed.
struct SecondBase_1412E0420
{
    int nId;                                // 0x08
    Host_1412E0420* pHost;                  // 0x10

    __forceinline void Unregister() { pHost->Remove(nId); }
    virtual ~SecondBase_1412E0420()
    {
        // non-original: a loop that runs once and does nothing; it keeps the two loads below behind the stores before them
        for (int nOnce = 1; nOnce; --nOnce) {}
        pHost->Remove(nId);
    }
};
struct __declspec(novtable) ThirdBase_1412E0420
{
    virtual ~ThirdBase_1412E0420() {}
};
extern const char g_000000014169EBE0[];   // 0x000000014169EBE0
struct Member30_1412E0420
{
    const void* pVtbl;
    void* p;

    __forceinline ~Member30_1412E0420() { pVtbl = g_000000014169EBE0; }
};

struct Base_1412E0420
{
    virtual ~Base_1412E0420() {}
};
struct Object_1412E0420 : Base_1412E0420, SecondBase_1412E0420, ThirdBase_1412E0420
{
    char unk0x028[8];
    Member30_1412E0420 t030;                // 0x30
    MemberA_1412E0420 t040;                 // 0x40
    char unk0x060[8];
    Registry_1412D66C0* pRegistry;          // 0x68
    char unk0x070[8];
    Vector_1412E0420 t070;                  // 0x78
    MemberB_1412E0420 t088;                 // 0x90
    MemberA_1412E0420 t0A8;                 // 0xB0

    Object_1412E0420();
    ~Object_1412E0420() override { sub_00000001412D66C0(pRegistry, (unsigned long long)static_cast<ThirdBase_1412E0420*>(this)); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412E0420::Object_1412E0420() {}

// 0x00000001412E0420 thunk vdtor:Object_1412E0420
