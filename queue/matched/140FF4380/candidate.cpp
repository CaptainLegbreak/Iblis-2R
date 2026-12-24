#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FF4380(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_140FF4380
{
    void* pData;

    __forceinline ~Buffer_140FF4380()
    {
        if (pData)
        {
            Free_140FF4380(pData);
            pData = nullptr;
        }
    }
};
struct Array_140E5F3C0;
void sub_0000000140E5F3C0(Array_140E5F3C0* pArray);   // 0x0000000140E5F3C0
struct Owner_140FF50F0;
void sub_0000000140FF50F0(Owner_140FF50F0* pThis);   // 0x0000000140FF50F0

struct MemberA_140FF4380
{
    char data[0x30];

    __forceinline ~MemberA_140FF4380() { sub_0000000140FF50F0((Owner_140FF50F0*)this); }
};
struct MemberB_140FF4380
{
    char data[0x10];

    __forceinline ~MemberB_140FF4380() { sub_0000000140E5F3C0((Array_140E5F3C0*)((void*)this)); }
};
struct Data_140FF4380
{
    char unk0x000[0x28];
    MemberA_140FF4380 t028;                 // 0x28
    Buffer_140FF4380 t058;                  // 0x58
    char unk0x060[8];
    MemberB_140FF4380 t068;                 // 0x68

    __forceinline void Destroy() { this->~Data_140FF4380(); }
};
struct Object_00000001405A5060
{
    virtual void DestroyObject(int nFlags);

    __forceinline void Destroy() { DestroyObject(0); }
};
template <class T>
__forceinline void Delete_140FF4380(T* p)
{
    if (p)
    {
        p->Destroy();
        Free_140FF4380(p);
    }
}

struct Base_140FF4380
{
    virtual ~Base_140FF4380() {}
};
struct Object_140FF4380 : Base_140FF4380
{
    char unk0x008[0x18];
    Data_140FF4380* p020;   // 0x20
    Object_00000001405A5060* p028;   // 0x28
    Object_00000001405A5060* p030;   // 0x30
    Buffer_140FF4380 t038;                  // 0x38

    Object_140FF4380();
    ~Object_140FF4380() override
    {
        Delete_140FF4380(p020);
        p020 = nullptr;
        Delete_140FF4380(p028);
        p028 = nullptr;
        Delete_140FF4380(p030);
        p030 = nullptr;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FF4380::Object_140FF4380() {}

// 0x0000000140FF4380 thunk vdtor:Object_140FF4380
