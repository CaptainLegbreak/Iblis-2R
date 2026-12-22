// A compiler-made scalar deleting destructor: the class over its two-base parent, a constructor the compiler emits
// its vtables from, and its deleting destructor, which the judge compares with the image.
#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A buffer the free hook gives back.
struct Buffer_140932500
{
    void* pData;

    __forceinline ~Buffer_140932500()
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
struct Interface_140932500
{
    virtual ~Interface_140932500();
    virtual void sub_0000000140938B70();
    virtual void sub_00000001409379A0();
    virtual void sub_0000000140936460();
    virtual void sub_00000001409363E0();
    virtual void sub_0000000140936430();
    virtual void sub_00000001409379B0();
    virtual void sub_0000000140936470();
    virtual void sub_0000000140938D60();
    virtual void sub_0000000140931C70();
    virtual void sub_0000000140937B70();
    virtual void sub_0000000140936A80();
    virtual void sub_00000001409364D0();
};
struct SecondBase_140932500
{
    virtual ~SecondBase_140932500();
    virtual void sub_00000001409C9530();   // 0x00000001409C9530
    virtual void sub_00000001409C9720();   // 0x00000001409C9720
};
struct Object_14093C6D0 : Interface_140932500, SecondBase_140932500
{
    char unk0x010[0x340];

    ~Object_14093C6D0() override;   // 0x0000000140938A70
};
struct Object_140932500 : Object_14093C6D0
{
    Object_140EE98F0 t350;                    // 0x350
    Object_140932390 t478;                    // 0x478
    Buffer_140932500 tBuffer;                // 0x708

    Object_140932500();
    ~Object_140932500() override {}
    void sub_0000000140938B70() override;   // 0x0000000140938B70
    void sub_00000001409379A0() override;   // 0x00000001409379A0
    void sub_0000000140936460() override;   // 0x0000000140936460
    void sub_00000001409363E0() override;   // 0x00000001409363E0
    void sub_0000000140936430() override;   // 0x0000000140936430
    void sub_00000001409379B0() override;   // 0x00000001409379B0
    void sub_0000000140936470() override;   // 0x0000000140936470
    void sub_0000000140938D60() override;   // 0x0000000140938D60
    void sub_0000000140931C70() override;   // 0x0000000140931C70
    void sub_0000000140937B70() override;   // 0x0000000140937B70
    void sub_0000000140936A80() override;   // 0x0000000140936A80
    void sub_00000001409364D0() override;   // 0x00000001409364D0
};

// the constructor makes the compiler emit the vtables and the deleting destructor (a helper: not compared)
Object_140932500::Object_140932500() {}

// 0x0000000140932500 thunk vdtor:Object_140932500
