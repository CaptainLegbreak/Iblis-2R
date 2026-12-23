#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_141078650(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_141078650
{
    void* pData;

    __forceinline ~Buffer_141078650()
    {
        if (pData)
        {
            Free_141078650(pData);
            pData = nullptr;
        }
    }
};
struct Array_140EE3690;
void sub_0000000140EE3690(Array_140EE3690* pArray);   // 0x0000000140EE3690
struct Owner_1410793C0;
void sub_00000001410793C0(Owner_1410793C0* pThis);   // 0x00000001410793C0

struct MemberA_141078650
{
    char data[0x30];

    __forceinline ~MemberA_141078650() { sub_00000001410793C0((Owner_1410793C0*)this); }
};
struct MemberB_141078650
{
    char data[0x10];

    __forceinline ~MemberB_141078650() { sub_0000000140EE3690((Array_140EE3690*)((void*)this)); }
};
struct Data_141078650
{
    char unk0x000[0x28];
    MemberA_141078650 t028;                 // 0x28
    Buffer_141078650 t058;                  // 0x58
    char unk0x060[8];
    MemberB_141078650 t068;                 // 0x68

    __forceinline void Destroy() { this->~Data_141078650(); }
};
struct Object_0000000140614050
{
    virtual void DestroyObject(int nFlags);

    __forceinline void Destroy() { DestroyObject(0); }
};
template <class T>
__forceinline void Delete_141078650(T* p)
{
    if (p)
    {
        p->Destroy();
        Free_141078650(p);
    }
}

struct Base_141078650
{
    virtual ~Base_141078650() {}
};
struct Object_141078650 : Base_141078650
{
    char unk0x008[0x18];
    Data_141078650* p020;   // 0x20
    Object_0000000140614050* p028;   // 0x28
    Object_0000000140614050* p030;   // 0x30
    Buffer_141078650 t038;                  // 0x38

    Object_141078650();
    ~Object_141078650() override
    {
        Delete_141078650(p020);
        p020 = nullptr;
        Delete_141078650(p028);
        p028 = nullptr;
        Delete_141078650(p030);
        p030 = nullptr;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141078650::Object_141078650() {}

// 0x0000000141078650 thunk vdtor:Object_141078650
