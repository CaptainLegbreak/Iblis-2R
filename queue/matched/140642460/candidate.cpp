// The Debug build's source for this function (Iblis-2R-Debug 0x141687830) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_141598180 {
struct Object_141598180;
struct Object_141598180
{
    char _unk0x00[0xB8];
    unsigned char nB8;                      // 0xB8
};

static __forceinline void sub_0000000141598180(Object_141598180* pArg1)
{
    pArg1->nB8 = 1;
}

}
namespace dbg_14158F900 {
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
static __forceinline void sub_0000000141598180(void* a0) { dbg_141598180::sub_0000000141598180((dbg_141598180::Object_141598180*)a0); }

static __forceinline void sub_000000014158F900()
{
    if ((*(void**)&g_0000000141E076A8))
        sub_0000000141598180((*(void**)&g_0000000141E076A8));
}

}
struct Object_141687830;
struct Object_141687830_1;
struct Object_141687830_1
{
    char _unk0x00[0x10];
    int n10;                                // 0x10
};
struct Object_141687830
{
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28(int);
    char _unk0x08[0xD8];
    int nE0;                                // 0xE0
};

static __forceinline int sub_000000014158F900() { dbg_14158F900::sub_000000014158F900(); return (int)0; }

// 0x0000000140642460
void sub_0000000140642460(Object_141687830* pArg1, Object_141687830_1* pArg2)
{
    if (pArg1->nE0 == 2)
    {
        switch (pArg2->n10)
        {
        case 15:
            pArg1->Slot28(0);
            sub_000000014158F900();
            break;
        case 16:
            pArg1->Slot28(1);
            sub_000000014158F900();
        }
        return;
    }
    if (pArg1->nE0 == 1)
    {
        switch (pArg2->n10)
        {
        case 17:
            pArg1->Slot28(2);
            sub_000000014158F900();
            break;
        case 18:
            pArg1->Slot28(3);
            sub_000000014158F900();
        }
    }
}
