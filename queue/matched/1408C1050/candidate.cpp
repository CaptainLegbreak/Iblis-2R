// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_1408C1050
{
    void* pData;

    __forceinline ~Buffer_1408C1050()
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
struct Interface_1408C1050
{
    virtual ~Interface_1408C1050();
    virtual void sub_00000001408C65E0();
    virtual void sub_00000001408C6130();
    virtual void sub_00000001408C53B0();
    virtual void sub_00000001408C5330();
    virtual void sub_00000001408C5380();
    virtual void sub_00000001408C6140();
    virtual void sub_00000001408C53E0();
    virtual void sub_00000001408C67D0();
    virtual void sub_00000001408C0480();
    virtual void sub_00000001408C6910();
    virtual void sub_00000001408C5470();
    virtual void sub_00000001408C5450();
};
struct SecondBase_1408C1050
{
    virtual ~SecondBase_1408C1050();
    virtual void sub_000000014095EB40();   // 0x000000014095EB40
    virtual void sub_000000014095F330();   // 0x000000014095F330
};
struct Object_1408CAD40 : Interface_1408C1050, SecondBase_1408C1050
{
    char unk0x010[0x5F8];

    ~Object_1408CAD40() override;   // 0x00000001408C64E0
};
struct Object_1408C1050 : Object_1408CAD40
{
    Object_140E5B7E0 t608;                    // 0x608
    Loader_140E57790 t778;                    // 0x778
    Object_1408C0E20 t850;                    // 0x850
    Object_1408C0ED0 tAA8;                    // 0xAA8
    Buffer_1408C1050 tBuffer;                // 0xCC8

    Object_1408C1050();
    ~Object_1408C1050() override {}
    void sub_00000001408C65E0() override;   // 0x00000001408C65E0
    void sub_00000001408C6130() override;   // 0x00000001408C6130
    void sub_00000001408C53B0() override;   // 0x00000001408C53B0
    void sub_00000001408C5330() override;   // 0x00000001408C5330
    void sub_00000001408C5380() override;   // 0x00000001408C5380
    void sub_00000001408C6140() override;   // 0x00000001408C6140
    void sub_00000001408C53E0() override;   // 0x00000001408C53E0
    void sub_00000001408C67D0() override;   // 0x00000001408C67D0
    void sub_00000001408C0480() override;   // 0x00000001408C0480
    void sub_00000001408C6910() override;   // 0x00000001408C6910
    void sub_00000001408C5470() override;   // 0x00000001408C5470
    void sub_00000001408C5450() override;   // 0x00000001408C5450
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_1408C1050::Object_1408C1050() {}

// 0x00000001408C1050 thunk vdtor:Object_1408C1050
