// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_1408C0BD0
{
    void* pData;

    __forceinline ~Buffer_1408C0BD0()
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
struct Object_140E655C0
{
    char data[0x128];

    ~Object_140E655C0();   // 0x0000000140E655C0
};
struct Object_1408C0B20
{
    char data[0x290];

    ~Object_1408C0B20();   // 0x00000001408C0B20
};

// The interface at the front of the object.
struct Interface_1408C0BD0
{
    virtual ~Interface_1408C0BD0();
    virtual void sub_00000001408C78E0();
    virtual void sub_00000001408C6130();
    virtual void sub_00000001408C4BF0();
    virtual void sub_00000001408C5500();
    virtual void sub_00000001408C5550();
    virtual void sub_00000001408C6140();
    virtual void sub_00000001408C5580();
    virtual void sub_00000001408C7AD0();
    virtual void sub_00000001408C0420();
    virtual void sub_00000001408C6910();
    virtual void sub_00000001408C5B90();
    virtual void sub_00000001408C55E0();
};
struct SecondBase_1408C0BD0
{
    virtual ~SecondBase_1408C0BD0();
    virtual void sub_000000014095EB40();   // 0x000000014095EB40
    virtual void sub_000000014095F330();   // 0x000000014095F330
};
struct Object_1408CAF40 : Interface_1408C0BD0, SecondBase_1408C0BD0
{
    char unk0x010[0x600];

    ~Object_1408CAF40() override;   // 0x00000001408C77E0
};
struct Object_1408C0BD0 : Object_1408CAF40
{
    Object_140E655C0 t610;                    // 0x610
    Object_1408C0B20 t738;                    // 0x738
    Buffer_1408C0BD0 tBuffer;                // 0x9C8

    Object_1408C0BD0();
    ~Object_1408C0BD0() override {}
    void sub_00000001408C78E0() override;   // 0x00000001408C78E0
    void sub_00000001408C6130() override;   // 0x00000001408C6130
    void sub_00000001408C4BF0() override;   // 0x00000001408C4BF0
    void sub_00000001408C5500() override;   // 0x00000001408C5500
    void sub_00000001408C5550() override;   // 0x00000001408C5550
    void sub_00000001408C6140() override;   // 0x00000001408C6140
    void sub_00000001408C5580() override;   // 0x00000001408C5580
    void sub_00000001408C7AD0() override;   // 0x00000001408C7AD0
    void sub_00000001408C0420() override;   // 0x00000001408C0420
    void sub_00000001408C6910() override;   // 0x00000001408C6910
    void sub_00000001408C5B90() override;   // 0x00000001408C5B90
    void sub_00000001408C55E0() override;   // 0x00000001408C55E0
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_1408C0BD0::Object_1408C0BD0() {}

// 0x00000001408C0BD0 thunk vdtor:Object_1408C0BD0
