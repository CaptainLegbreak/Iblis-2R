// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_1409325C0
{
    void* pData;

    __forceinline ~Buffer_1409325C0()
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
struct Interface_1409325C0
{
    virtual ~Interface_1409325C0();
    virtual void sub_0000000140938560();
    virtual void sub_00000001409379A0();
    virtual void sub_00000001409375C0();
    virtual void sub_0000000140937540();
    virtual void sub_0000000140937590();
    virtual void sub_00000001409379B0();
    virtual void sub_00000001409375F0();
    virtual void sub_0000000140938750();
    virtual void sub_0000000140931CB0();
    virtual void sub_0000000140938890();
    virtual void sub_0000000140937680();
    virtual void sub_0000000140937660();
};
struct SecondBase_1409325C0
{
    virtual ~SecondBase_1409325C0();
    virtual void sub_00000001409C5B40();   // 0x00000001409C5B40
    virtual void sub_00000001409C5FB0();   // 0x00000001409C5FB0
};
struct Object_14093C670 : Interface_1409325C0, SecondBase_1409325C0
{
    char unk0x010[0x4D8];

    ~Object_14093C670() override;   // 0x0000000140938460
};
struct Object_1409325C0 : Object_14093C670
{
    Object_140EDFAB0 t4E8;                    // 0x4E8
    Loader_140EDBA60 t658;                    // 0x658
    Object_140932690 t730;                    // 0x730
    Object_140932740 t988;                    // 0x988
    Buffer_1409325C0 tBuffer;                // 0xBA8

    Object_1409325C0();
    ~Object_1409325C0() override {}
    void sub_0000000140938560() override;   // 0x0000000140938560
    void sub_00000001409379A0() override;   // 0x00000001409379A0
    void sub_00000001409375C0() override;   // 0x00000001409375C0
    void sub_0000000140937540() override;   // 0x0000000140937540
    void sub_0000000140937590() override;   // 0x0000000140937590
    void sub_00000001409379B0() override;   // 0x00000001409379B0
    void sub_00000001409375F0() override;   // 0x00000001409375F0
    void sub_0000000140938750() override;   // 0x0000000140938750
    void sub_0000000140931CB0() override;   // 0x0000000140931CB0
    void sub_0000000140938890() override;   // 0x0000000140938890
    void sub_0000000140937680() override;   // 0x0000000140937680
    void sub_0000000140937660() override;   // 0x0000000140937660
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_1409325C0::Object_1409325C0() {}

// 0x00000001409325C0 thunk vdtor:Object_1409325C0
