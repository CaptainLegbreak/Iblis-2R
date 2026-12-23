#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct Array_1410F4430;
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
struct Array_1410F41A0;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
struct Object_1410F3F00;
void sub_00000001410F3F00(Object_1410F3F00** ppObject);   // 0x00000001410F3F00
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Lock_1410EEF20
{
    char tSection[40];

    __forceinline ~Lock_1410EEF20() { DeleteCriticalSection(tSection); }
};
struct Metadata_1410EEF20
{
    void* p;

    __forceinline ~Metadata_1410EEF20() { sub_0000000140A7CCF0(this); }
};
struct MessageLite_1410EEF20
{
    virtual ~MessageLite_1410EEF20() {}
};
struct Message_1410EEF20 : MessageLite_1410EEF20
{
    Metadata_1410EEF20 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_1410EEF20() override {}
};
struct MemberA_1410EEF20
{
    char data[0x18];

    __forceinline ~MemberA_1410EEF20() { sub_00000001410F4430((Array_1410F4430*)this); }
};
struct MemberB_1410EEF20
{
    char data[8];

    __forceinline ~MemberB_1410EEF20() { sub_00000001410F3F00((Object_1410F3F00**)this); }
};
struct MemberD_1410EEF20
{
    char data[0x20];

    __forceinline ~MemberD_1410EEF20() { sub_0000000140900760((Map_140900760*)this); }
};
struct Object_1411377A0
{
    char data[0x20];

    ~Object_1411377A0();                    // 0x00000001411377A0
};
struct OwnedPtr_1410EEF20
{
    Object_1411377A0* p;

    __forceinline ~OwnedPtr_1410EEF20() { delete p; }
};
struct Table_1410F40C0
{
    char data[0x20];

    void Destroy();                         // 0x00000001410F40C0
    __forceinline ~Table_1410F40C0() { Destroy(); }
};
struct SharedList_1410EEF20
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10

    __forceinline ~SharedList_1410EEF20()
    {
        AcquireSRWLockExclusive(&pLock);
        ReleaseSRWLockExclusive(&pLock);
        p10 = nullptr;
        p08 = nullptr;
    }
};
struct Base_1410EEF20
{
    virtual ~Base_1410EEF20() { sub_00000001410F41A0((Array_1410F41A0*)&t010); }
    char unk0x008[8];
    MemberA_1410EEF20 t010;                 // 0x10
};
struct Object_1410EEF20 : Base_1410EEF20
{
    Table_1410F40C0 t028;                   // 0x028
    SharedList_1410EEF20 t048;              // 0x048
    char unk0x060[8];
    MemberB_1410EEF20 t068;                 // 0x068
    Lock_1410EEF20 t070;                    // 0x070
    OwnedPtr_1410EEF20 t098;                // 0x098
    Message_1410EEF20 t0A0;                 // 0x0A0
    MemberA_1410EEF20 t0C0;                 // 0x0C0
    char unk0x0d8[8];
    MemberD_1410EEF20 t0E0;                 // 0x0E0
    Lock_1410EEF20 t100;                    // 0x100
    char unk0x128[8];
    MemberD_1410EEF20 t130;                 // 0x130
    Lock_1410EEF20 t150;                    // 0x150

    Object_1410EEF20();
    ~Object_1410EEF20() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410EEF20::Object_1410EEF20() {}

// 0x00000001410EEF20 thunk vdtor:Object_1410EEF20
