#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct Array_141070150;
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
struct Array_14106FEC0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
struct Object_14106FC20;
void sub_000000014106FC20(Object_14106FC20** ppObject);   // 0x000000014106FC20
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Lock_14106AC40
{
    char tSection[40];

    __forceinline ~Lock_14106AC40() { DeleteCriticalSection(tSection); }
};
struct Metadata_14106AC40
{
    void* p;

    __forceinline ~Metadata_14106AC40() { sub_0000000140A02FE0(this); }
};
struct MessageLite_14106AC40
{
    virtual ~MessageLite_14106AC40() {}
};
struct Message_14106AC40 : MessageLite_14106AC40
{
    Metadata_14106AC40 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_14106AC40() override {}
};
struct MemberA_14106AC40
{
    char data[0x18];

    __forceinline ~MemberA_14106AC40() { sub_0000000141070150((Array_141070150*)this); }
};
struct MemberB_14106AC40
{
    char data[8];

    __forceinline ~MemberB_14106AC40() { sub_000000014106FC20((Object_14106FC20**)this); }
};
struct MemberD_14106AC40
{
    char data[0x20];

    __forceinline ~MemberD_14106AC40() { sub_000000014088F1C0((Map_14088F1C0*)this); }
};
struct Object_1410B3160
{
    char data[0x20];

    ~Object_1410B3160();                    // 0x00000001410B3160
};
struct OwnedPtr_14106AC40
{
    Object_1410B3160* p;

    __forceinline ~OwnedPtr_14106AC40() { delete p; }
};
struct Table_14106FDE0
{
    char data[0x20];

    void Destroy();                         // 0x000000014106FDE0
    __forceinline ~Table_14106FDE0() { Destroy(); }
};
struct SharedList_14106AC40
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10

    __forceinline ~SharedList_14106AC40()
    {
        AcquireSRWLockExclusive(&pLock);
        ReleaseSRWLockExclusive(&pLock);
        p10 = nullptr;
        p08 = nullptr;
    }
};
struct Base_14106AC40
{
    virtual ~Base_14106AC40() { sub_000000014106FEC0((Array_14106FEC0*)&t010); }
    char unk0x008[8];
    MemberA_14106AC40 t010;                 // 0x10
};
struct Object_14106AC40 : Base_14106AC40
{
    Table_14106FDE0 t028;                   // 0x028
    SharedList_14106AC40 t048;              // 0x048
    char unk0x060[8];
    MemberB_14106AC40 t068;                 // 0x068
    Lock_14106AC40 t070;                    // 0x070
    OwnedPtr_14106AC40 t098;                // 0x098
    Message_14106AC40 t0A0;                 // 0x0A0
    MemberA_14106AC40 t0C0;                 // 0x0C0
    char unk0x0d8[8];
    MemberD_14106AC40 t0E0;                 // 0x0E0
    Lock_14106AC40 t100;                    // 0x100
    char unk0x128[8];
    MemberD_14106AC40 t130;                 // 0x130
    Lock_14106AC40 t150;                    // 0x150

    Object_14106AC40();
    ~Object_14106AC40() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14106AC40::Object_14106AC40() {}

// 0x000000014106AC40 thunk vdtor:Object_14106AC40
