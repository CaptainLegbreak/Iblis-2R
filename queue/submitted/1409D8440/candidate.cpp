// The Debug build's source for this function (Iblis-2R-Debug 0x14334B340) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <intrin.h>
namespace dbg_143323400 {
struct Object_143323400;
struct Object_143323400
{
    char _unk0x00[0x10];
    int n10;                                // 0x10
};

static __forceinline bool sub_0000000143323400(Object_143323400* pArg1, int otherSlot)
{
    return pArg1->n10 == otherSlot;
}

}
namespace dbg_14331C0D0 {
struct Object_143323400;
struct Object_14331C0D0;
struct Object_14331C0D0_1;
struct Object_14331C0D0
{
    char _unk0x00[0x18];
    unsigned char n18;                  // 0x18
};
struct Object_14331C0D0_1
{
    int n00;                            // 0x00
};

static __forceinline bool sub_0000000143323400(Object_143323400* a0, int a1) { return dbg_143323400::sub_0000000143323400((dbg_143323400::Object_143323400*)a0, a1); }

static __forceinline void* sub_000000014331C0D0(Object_14331C0D0* pArg1, void* pArg2, Object_14331C0D0_1* pArg3)
{
    for (; pArg1 != pArg2; pArg1 = (Object_14331C0D0*)(&pArg1->n18))
    {
        if (sub_0000000143323400((Object_143323400*)pArg1, pArg3->n00))
        {
            break;
        }
    }
    return pArg1;
}

}
namespace dbg_143340ED0 {
static __forceinline void sub_0000000143340ED0(void** pArg1)
{
    *pArg1 = nullptr;
}

}
namespace dbg_1433410A0 {
struct sub_00000001433410A0_Object
{
    long long field;    // +0x0
};

static __forceinline bool sub_00000001433410A0(sub_00000001433410A0_Object* pObject)
{
    return pObject->field != 0;
}

}
namespace dbg_143345A60 {
struct Object_143345A60;
struct Object_143345A60_1;
struct Object_143345A60_2;
struct Object_143345A60
{
    long long _unk0x00[2];
};
struct Object_143345A60_2
{
    long long _unk0x00[2];
};
struct Object_143345A60_1
{
    char _unk0x00[0xC18];
    Object_143345A60_2 aC18[64];
    void* p1018;                        // 0x1018
};

static __forceinline bool sub_00000001433410A0(void* a0) { return dbg_1433410A0::sub_00000001433410A0((dbg_1433410A0::sub_00000001433410A0_Object*)a0); }

static __forceinline void sub_0000000143345A60(Object_143345A60_1* pArg1, unsigned int slot, void* view)
{
    *(Object_143345A60*)(&pArg1->aC18[slot]) = *(Object_143345A60*)view;
    pArg1->p1018 = (void*)((long long)pArg1->p1018 & ~((long long)((void*)1) << slot) | (unsigned long long)(unsigned int)sub_00000001433410A0(view) << slot);
}

}
namespace dbg_1433488E0 {
struct Object_1433488E0;
struct Object_1433488E0
{
    virtual void Slot0();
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
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68(int, int, void*, void*);
};

static __forceinline void sub_00000001433488E0(Object_1433488E0* pArg1, int nArg2, int nArg3, void* pArg4)
{
    pArg1->Slot68(nArg2, nArg3, pArg4, nullptr);
}

}
namespace dbg_1432EAC30 {
static __forceinline int sub_00000001432EAC30(unsigned long* pIndex, unsigned long long nMask)
{
    return _BitScanForward64(pIndex, nMask);
}

}
namespace dbg_1432EAC60 {
static __forceinline int sub_00000001432EAC60(unsigned long* pIndex, unsigned long long nMask)
{
    return _BitScanReverse64(pIndex, nMask);
}

}
namespace dbg_14334B920 {
struct Object_14334B920;
struct Object_14334B920
{
    char _unk0x00[0x1018];
    void* p1018;                            // 0x1018
    int n1020;                              // 0x1020
    int n1024;                              // 0x1024
};

static __forceinline int sub_00000001432EAC30(void* a0, void* a1) { return dbg_1432EAC30::sub_00000001432EAC30((unsigned long*)a0, (unsigned long long)(unsigned long long)a1); }
static __forceinline int sub_00000001432EAC60(void* a0, void* a1) { return dbg_1432EAC60::sub_00000001432EAC60((unsigned long*)a0, (unsigned long long)(unsigned long long)a1); }

static __forceinline void sub_000000014334B920(Object_14334B920* pArg1)
{
    pArg1->n1020 = 0;
    pArg1->n1024 = 0;
    int bitIndex;
    if (sub_00000001432EAC30(&bitIndex, pArg1->p1018))
        pArg1->n1020 = bitIndex;
    if (sub_00000001432EAC60(&bitIndex, pArg1->p1018))
        pArg1->n1024 = bitIndex - pArg1->n1020 + 1;
}

}
struct Object_14331C0D0;
struct Object_14331C0D0_1;
struct Object_1433488E0;
struct Object_14334B920;
struct Object_14334B340;
struct Object_14334B340_1;
struct Object_14334B340_2;
struct Object_14334B340_3;
struct Object_14334B340_4;
struct Object_14334B340_5;
struct Object_14334B340_6;
struct Object_14334B340_4
{
    long long _unk0x00[2];
};
struct Object_14334B340
{
    char _unk0x00[0xC00];
    void* pC00;                         // 0xC00
    void* pC08;                         // 0xC08
    unsigned int nC10;                  // 0xC10
    unsigned int nC14;                  // 0xC14
    Object_14334B340_4 aC18[64];
    void* p1018;                        // 0x1018
    int n1020;                          // 0x1020
    unsigned int n1024;                 // 0x1024
};
struct Object_14334B340_1
{
    long long _unk0x00[3];
};
struct Object_14334B340_2
{
    long long _unk0x00[3];
};
struct Object_14334B340_3
{
    long long _unk0x00[2];
};
struct Object_14334B340_5
{
    void* _unk0x00[2];
    unsigned int n10;                   // 0x10
    int _unk0x14;
};
struct Object_14334B340_6
{
    long long _unk0x00[3];
};

static __forceinline void* sub_000000014331C0D0(Object_14331C0D0* a0, void* a1, Object_14331C0D0_1* a2) { return (void*)dbg_14331C0D0::sub_000000014331C0D0((dbg_14331C0D0::Object_14331C0D0*)a0, (void*)a1, (dbg_14331C0D0::Object_14331C0D0_1*)a2); }
static __forceinline void sub_0000000143340ED0(void* a0) { dbg_143340ED0::sub_0000000143340ED0((void**)a0); }
static __forceinline void sub_0000000143345A60(void* a0, int a1, void* a2) { dbg_143345A60::sub_0000000143345A60((dbg_143345A60::Object_143345A60_1*)a0, (unsigned int)a1, (void*)a2); }
static __forceinline void sub_00000001433488E0(Object_1433488E0* a0, int a1, int a2, void* a3) { dbg_1433488E0::sub_00000001433488E0((dbg_1433488E0::Object_1433488E0*)a0, a1, a2, (void*)a3); }
static __forceinline void sub_000000014334B920(Object_14334B920* a0) { dbg_14334B920::sub_000000014334B920((dbg_14334B920::Object_14334B920*)a0); }

// 0x00000001409D8440
void sub_00000001409D8440(Object_14334B340* pArg1, void* context, void* slotsMask)
{
    slotsMask = (void*)((long long)slotsMask & (long long)pArg1->p1018);
    if (!slotsMask)
    {
        return;
    }
    unsigned int i = 0;
    for (; i < pArg1->n1024; ++i)
    {
        unsigned int slot = pArg1->n1020 + i;
        if ((long long)slotsMask & (long long)((void*)1) << slot)
        {
            if (sub_000000014331C0D0((Object_14331C0D0*)pArg1->pC00, (Object_14334B340_1*)pArg1->pC00 + pArg1->nC10, (Object_14331C0D0_1*)(&slot)) == (Object_14334B340_1*)pArg1->pC00 + pArg1->nC10 && sub_000000014331C0D0((Object_14331C0D0*)pArg1->pC08, (Object_14334B340_2*)pArg1->pC08 + pArg1->nC14, (Object_14331C0D0_1*)(&slot)) == (Object_14334B340_2*)pArg1->pC08 + pArg1->nC14)
            {
                Object_14334B340_5 tLocal4;
                *(Object_14334B340_3*)(&tLocal4) = *(Object_14334B340_3*)(&pArg1->aC18[slot]);
                tLocal4.n10 = slot;
                *(Object_14334B340_6*)((Object_14334B340_1*)pArg1->pC00 + pArg1->nC10) = *(Object_14334B340_6*)(&tLocal4);
                ++pArg1->nC10;
            }
            sub_0000000143340ED0(&pArg1->aC18[slot]);
            sub_0000000143345A60(pArg1, slot, &pArg1->aC18[slot]);
            sub_00000001433488E0((Object_1433488E0*)context, slot, 1, &pArg1->aC18[slot]);
        }
    }
    sub_000000014334B920((Object_14334B920*)pArg1);
}
