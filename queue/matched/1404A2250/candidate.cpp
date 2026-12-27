// The Debug build's source for this function (Iblis-2R-Debug 0x140FC5AC0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140FC6680 {
struct Object_140FC6680;
struct Object_140FC6680
{
    char _unk0x00[0x14];
    int n14;                                // 0x14
    void* p18;                              // 0x18
};

static __forceinline bool sub_0000000140FC6680(Object_140FC6680* pArg1)
{
    if (pArg1->n14 != 3)
        return false;
    if (pArg1->p18)
        return false;
    return true;
}

}
namespace dbg_140FC65B0 {
struct Object_140FC65B0;
struct Object_140FC65B0
{
    char _unk0x00[0x14];
    int n14;                            // 0x14
    char _unk0x18[0x8];
    void* p20;                          // 0x20
};

static __forceinline bool sub_0000000140FC65B0(Object_140FC65B0* pArg1, void* pArg2)
{
    if (pArg1->n14 != 2)
    {
        return false;
    }
    if (pArg1->p20 != pArg2)
    {
        return false;
    }
    if (!pArg2)
    {
        return false;
    }
    return true;
}

}
namespace dbg_140FC6630 {
struct Object_140FC6630;
struct Object_140FC6630
{
    char _unk0x00[0x14];
    int n14;                            // 0x14
    void* p18;                          // 0x18
};

static __forceinline bool sub_0000000140FC6630(Object_140FC6630* pArg1, void* pArg2)
{
    if (pArg1->n14 != 3)
    {
        return false;
    }
    if (pArg1->p18 != pArg2)
    {

    }
    if (!pArg2)
    {
        return false;
    }
    return true;
}

}
namespace dbg_140FC66B0 {
struct Object_140FC66B0;
struct Object_140FC66B0
{
    char _unk0x00[0x14];
    int n14;                                // 0x14
};

static __forceinline bool sub_0000000140FC66B0(Object_140FC66B0* pArg1)
{
    return pArg1->n14 == 1;
}

}
namespace dbg_140FC66F0 {
struct Object_140FC66F0;
struct Object_140FC66F0
{
    char _unk0x00[0x18];
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

static __forceinline bool sub_0000000140FC65B0(void* a0, void* a1) { return dbg_140FC65B0::sub_0000000140FC65B0((dbg_140FC65B0::Object_140FC65B0*)a0, (void*)a1); }
static __forceinline bool sub_0000000140FC6630(void* a0, void* a1) { return dbg_140FC6630::sub_0000000140FC6630((dbg_140FC6630::Object_140FC6630*)a0, (void*)a1); }
static __forceinline bool sub_0000000140FC66B0(void* a0) { return dbg_140FC66B0::sub_0000000140FC66B0((dbg_140FC66B0::Object_140FC66B0*)a0); }

static __forceinline bool sub_0000000140FC66F0(Object_140FC66F0* pArg1)
{
    return sub_0000000140FC66B0(pArg1) || sub_0000000140FC6630(pArg1, pArg1->p18) || sub_0000000140FC65B0(pArg1, pArg1->p20);
}

}
struct Object_140FC5AC0;
struct Object_140FC5AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    char _unk0x08[0x2E8];
    unsigned char n2F0;                     // 0x2F0
};

static __forceinline bool sub_0000000140FC6680(void* a0) { return dbg_140FC6680::sub_0000000140FC6680((dbg_140FC6680::Object_140FC6680*)a0); }
static __forceinline bool sub_0000000140FC66F0(void* a0) { return dbg_140FC66F0::sub_0000000140FC66F0((dbg_140FC66F0::Object_140FC66F0*)a0); }

// 0x00000001404A2250
void sub_00000001404A2250(Object_140FC5AC0* pArg1)
{
    if (sub_0000000140FC66F0(pArg1) || sub_0000000140FC6680(pArg1))
    {
        pArg1->n2F0 = 1;
        pArg1->Slot3();
    }
}
