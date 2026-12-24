// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_1408C0C90
{
    void* pData;

    __forceinline ~Buffer_1408C0C90()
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
struct Interface_1408C0C90
{
    virtual ~Interface_1408C0C90();
    virtual void sub_00000001408C7300();
    virtual void sub_00000001408C6130();
    virtual void sub_00000001408C4BF0();
    virtual void sub_00000001408C4B70();
    virtual void sub_00000001408C4BC0();
    virtual void sub_00000001408C6140();
    virtual void sub_00000001408C4C00();
    virtual void sub_00000001408C74F0();
    virtual void sub_00000001408C0400();
    virtual void sub_00000001408C6300();
    virtual void sub_00000001408C5210();
    virtual void sub_00000001408C4C60();
};
struct SecondBase_1408C0C90
{
    virtual ~SecondBase_1408C0C90();
    virtual void sub_0000000140956920();   // 0x0000000140956920
    virtual void sub_0000000140956B10();   // 0x0000000140956B10
};
struct Object_1408CAE60 : Interface_1408C0C90, SecondBase_1408C0C90
{
    char unk0x010[0x340];

    ~Object_1408CAE60() override;   // 0x00000001408C7200
};
struct Object_1408C0C90 : Object_1408CAE60
{
    Object_140E655C0 t350;                    // 0x350
    Object_1408C0B20 t478;                    // 0x478
    Buffer_1408C0C90 tBuffer;                // 0x708

    Object_1408C0C90();
    ~Object_1408C0C90() override {}
    void sub_00000001408C7300() override;   // 0x00000001408C7300
    void sub_00000001408C6130() override;   // 0x00000001408C6130
    void sub_00000001408C4BF0() override;   // 0x00000001408C4BF0
    void sub_00000001408C4B70() override;   // 0x00000001408C4B70
    void sub_00000001408C4BC0() override;   // 0x00000001408C4BC0
    void sub_00000001408C6140() override;   // 0x00000001408C6140
    void sub_00000001408C4C00() override;   // 0x00000001408C4C00
    void sub_00000001408C74F0() override;   // 0x00000001408C74F0
    void sub_00000001408C0400() override;   // 0x00000001408C0400
    void sub_00000001408C6300() override;   // 0x00000001408C6300
    void sub_00000001408C5210() override;   // 0x00000001408C5210
    void sub_00000001408C4C60() override;   // 0x00000001408C4C60
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_1408C0C90::Object_1408C0C90() {}

// 0x00000001408C0C90 thunk vdtor:Object_1408C0C90
