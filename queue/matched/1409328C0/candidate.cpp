// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_1409328C0
{
    void* pData;

    __forceinline ~Buffer_1409328C0()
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
struct Object_140EDFAB0
{
    char data[0x170];

    ~Object_140EDFAB0();   // 0x0000000140EDFAB0
};
struct Loader_140EDBA60
{
    char data[0xD8];

    ~Loader_140EDBA60();   // 0x0000000140EDBA60
};
struct Object_140932690
{
    char data[0x258];

    ~Object_140932690();   // 0x0000000140932690
};
struct Object_140932740
{
    char data[0x220];

    ~Object_140932740();   // 0x0000000140932740
};

// The interface at the front of the object.
struct Interface_1409328C0
{
    virtual ~Interface_1409328C0();
    virtual void sub_0000000140937E50();
    virtual void sub_00000001409379A0();
    virtual void sub_0000000140936C20();
    virtual void sub_0000000140936BA0();
    virtual void sub_0000000140936BF0();
    virtual void sub_00000001409379B0();
    virtual void sub_0000000140936C50();
    virtual void sub_0000000140938040();
    virtual void sub_0000000140931CF0();
    virtual void sub_0000000140938180();
    virtual void sub_0000000140936CE0();
    virtual void sub_0000000140936CC0();
};
struct SecondBase_1409328C0
{
    virtual ~SecondBase_1409328C0();
    virtual void sub_00000001409D1750();   // 0x00000001409D1750
    virtual void sub_00000001409D1F40();   // 0x00000001409D1F40
};
struct Object_14093C5B0 : Interface_1409328C0, SecondBase_1409328C0
{
    char unk0x010[0x5F8];

    ~Object_14093C5B0() override;   // 0x0000000140937D50
};
struct Object_1409328C0 : Object_14093C5B0
{
    Object_140EDFAB0 t608;                    // 0x608
    Loader_140EDBA60 t778;                    // 0x778
    Object_140932690 t850;                    // 0x850
    Object_140932740 tAA8;                    // 0xAA8
    Buffer_1409328C0 tBuffer;                // 0xCC8

    Object_1409328C0();
    ~Object_1409328C0() override {}
    void sub_0000000140937E50() override;   // 0x0000000140937E50
    void sub_00000001409379A0() override;   // 0x00000001409379A0
    void sub_0000000140936C20() override;   // 0x0000000140936C20
    void sub_0000000140936BA0() override;   // 0x0000000140936BA0
    void sub_0000000140936BF0() override;   // 0x0000000140936BF0
    void sub_00000001409379B0() override;   // 0x00000001409379B0
    void sub_0000000140936C50() override;   // 0x0000000140936C50
    void sub_0000000140938040() override;   // 0x0000000140938040
    void sub_0000000140931CF0() override;   // 0x0000000140931CF0
    void sub_0000000140938180() override;   // 0x0000000140938180
    void sub_0000000140936CE0() override;   // 0x0000000140936CE0
    void sub_0000000140936CC0() override;   // 0x0000000140936CC0
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_1409328C0::Object_1409328C0() {}

// 0x00000001409328C0 thunk vdtor:Object_1409328C0
