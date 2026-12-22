// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_140932440
{
    void* pData;

    __forceinline ~Buffer_140932440()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = nullptr;
        }
    }
};
struct Object_140EE98F0
{
    char data[0x128];

    ~Object_140EE98F0();   // 0x0000000140EE98F0
};
struct Object_140932390
{
    char data[0x290];

    ~Object_140932390();   // 0x0000000140932390
};

// The interface at the front of the object.
struct Interface_140932440
{
    virtual ~Interface_140932440();
    virtual void sub_0000000140939150();
    virtual void sub_00000001409379A0();
    virtual void sub_0000000140936460();
    virtual void sub_0000000140936D70();
    virtual void sub_0000000140936DC0();
    virtual void sub_00000001409379B0();
    virtual void sub_0000000140936DF0();
    virtual void sub_0000000140939340();
    virtual void sub_0000000140931C90();
    virtual void sub_0000000140938180();
    virtual void sub_0000000140937400();
    virtual void sub_0000000140936E50();
};
struct SecondBase_140932440
{
    virtual ~SecondBase_140932440();
    virtual void sub_00000001409D1750();   // 0x00000001409D1750
    virtual void sub_00000001409D1F40();   // 0x00000001409D1F40
};
struct Object_14093C7B0 : Interface_140932440, SecondBase_140932440
{
    char unk0x010[0x600];

    ~Object_14093C7B0() override;   // 0x0000000140939050
};
struct Object_140932440 : Object_14093C7B0
{
    Object_140EE98F0 t610;                    // 0x610
    Object_140932390 t738;                    // 0x738
    Buffer_140932440 tBuffer;                // 0x9C8

    Object_140932440();
    ~Object_140932440() override {}
    void sub_0000000140939150() override;   // 0x0000000140939150
    void sub_00000001409379A0() override;   // 0x00000001409379A0
    void sub_0000000140936460() override;   // 0x0000000140936460
    void sub_0000000140936D70() override;   // 0x0000000140936D70
    void sub_0000000140936DC0() override;   // 0x0000000140936DC0
    void sub_00000001409379B0() override;   // 0x00000001409379B0
    void sub_0000000140936DF0() override;   // 0x0000000140936DF0
    void sub_0000000140939340() override;   // 0x0000000140939340
    void sub_0000000140931C90() override;   // 0x0000000140931C90
    void sub_0000000140938180() override;   // 0x0000000140938180
    void sub_0000000140937400() override;   // 0x0000000140937400
    void sub_0000000140936E50() override;   // 0x0000000140936E50
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_140932440::Object_140932440() {}

// 0x0000000140932440 thunk vdtor:Object_140932440
