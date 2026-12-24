// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_1408C0D50
{
    void* pData;

    __forceinline ~Buffer_1408C0D50()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
            pData = nullptr;
        }
    }
};
struct Object_140E5B7E0
{
    char data[0x170];

    ~Object_140E5B7E0();   // 0x0000000140E5B7E0
};
struct Loader_140E57790
{
    char data[0xD8];

    ~Loader_140E57790();   // 0x0000000140E57790
};
struct Object_1408C0E20
{
    char data[0x258];

    ~Object_1408C0E20();   // 0x00000001408C0E20
};
struct Object_1408C0ED0
{
    char data[0x220];

    ~Object_1408C0ED0();   // 0x00000001408C0ED0
};

// The interface at the front of the object.
struct Interface_1408C0D50
{
    virtual ~Interface_1408C0D50();
    virtual void sub_00000001408C6CF0();
    virtual void sub_00000001408C6130();
    virtual void sub_00000001408C5D50();
    virtual void sub_00000001408C5CD0();
    virtual void sub_00000001408C5D20();
    virtual void sub_00000001408C6140();
    virtual void sub_00000001408C5D80();
    virtual void sub_00000001408C6EE0();
    virtual void sub_00000001408C0440();
    virtual void sub_00000001408C7020();
    virtual void sub_00000001408C5E10();
    virtual void sub_00000001408C5DF0();
};
struct SecondBase_1408C0D50
{
    virtual ~SecondBase_1408C0D50();
    virtual void sub_0000000140952F30();   // 0x0000000140952F30
    virtual void sub_00000001409533A0();   // 0x00000001409533A0
};
struct Object_1408CAE00 : Interface_1408C0D50, SecondBase_1408C0D50
{
    char unk0x010[0x4D8];

    ~Object_1408CAE00() override;   // 0x00000001408C6BF0
};
struct Object_1408C0D50 : Object_1408CAE00
{
    Object_140E5B7E0 t4E8;                    // 0x4E8
    Loader_140E57790 t658;                    // 0x658
    Object_1408C0E20 t730;                    // 0x730
    Object_1408C0ED0 t988;                    // 0x988
    Buffer_1408C0D50 tBuffer;                // 0xBA8

    Object_1408C0D50();
    ~Object_1408C0D50() override {}
    void sub_00000001408C6CF0() override;   // 0x00000001408C6CF0
    void sub_00000001408C6130() override;   // 0x00000001408C6130
    void sub_00000001408C5D50() override;   // 0x00000001408C5D50
    void sub_00000001408C5CD0() override;   // 0x00000001408C5CD0
    void sub_00000001408C5D20() override;   // 0x00000001408C5D20
    void sub_00000001408C6140() override;   // 0x00000001408C6140
    void sub_00000001408C5D80() override;   // 0x00000001408C5D80
    void sub_00000001408C6EE0() override;   // 0x00000001408C6EE0
    void sub_00000001408C0440() override;   // 0x00000001408C0440
    void sub_00000001408C7020() override;   // 0x00000001408C7020
    void sub_00000001408C5E10() override;   // 0x00000001408C5E10
    void sub_00000001408C5DF0() override;   // 0x00000001408C5DF0
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_1408C0D50::Object_1408C0D50() {}

// 0x00000001408C0D50 thunk vdtor:Object_1408C0D50
