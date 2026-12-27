// The Debug build's source for this function (Iblis-2R-Debug 0x14520A340) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_143C60060 {
static __forceinline void* sub_0000000143C60060(int nArg1, int nArg2)
{
    return (void*)(((long long)nArg1 << 32) + (unsigned long long)(unsigned int)nArg2);
}

}
namespace dbg_14520A4F0 {
struct Object_14520A4F0;
struct Object_14520A4F0_1;
struct Object_14520A4F0_1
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
};
struct Object_14520A4F0
{
    char _unk0x00[0x28];
    Object_14520A4F0_1* p28;                // 0x28
    char _unk0x30[0x338];
    unsigned char n368;                     // 0x368
};

static __forceinline void sub_000000014520A4F0(Object_14520A4F0* pArg1)
{
    pArg1->n368 = 0;
    pArg1->p28->Slot15();
}

}
namespace dbg_145212B40 {
static __forceinline bool sub_0000000145212B40(void** pArg1, void** pArg2)
{
    return *pArg1 != *pArg2;
}

}
namespace dbg_145212F10 {
struct Object_140388970;
struct Object_140388970
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_0000000145212F10(Object_140388970** pArg1)
{
    return &(*pArg1)->n08;
}

}
namespace dbg_145213020 {
struct Object_140388B30;
struct Object_140388B30_1;
struct Object_140388B30_2;
struct Object_140388B30_2
{
    Object_140388B30_1* p00;                // 0x00
};
struct Object_140388B30_1
{
    Object_140388B30_1* p00;                // 0x00
};
struct Object_140388B30
{
    Object_140388B30_1* p00;                // 0x00
    Object_140388B30_2* p08;                // 0x08
    Object_140388B30_2* p10;                // 0x10
};

static __forceinline void* sub_0000000145213020(Object_140388B30* pArg1)
{
    if (pArg1->p00)
        pArg1->p00 = pArg1->p00->p00;
    if (!pArg1->p00)
    {
        for (;;)
        {
            ++pArg1->p08;
            if (pArg1->p08 >= pArg1->p10)
                break;
            pArg1->p00 = pArg1->p08->p00;
            if (pArg1->p00)
                break;
        }
    }
    return pArg1;
}

}
namespace dbg_145211000 {
struct Object_1403554F0;
struct Object_1403554F0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

static __forceinline void* sub_0000000145211000(Object_1403554F0* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = pArg3;
    pArg1->p10 = pArg4;
    return pArg1;
}

}
namespace dbg_145218E50 {
struct Object_145170EE0;
struct Object_145170EE0_1;
struct Object_145170EE0_1
{
    void* p00;                              // 0x00
    void* _unk0x08[2];
};
struct Object_145170EE0
{
    long long n00;                          // 0x00
    void** p08;                             // 0x08
};

static __forceinline void* sub_0000000145211000(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_145211000::sub_0000000145211000((dbg_145211000::Object_1403554F0*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_0000000145213020(void* a0) { return (void*)dbg_145213020::sub_0000000145213020((dbg_145213020::Object_140388B30*)a0); }

static __forceinline void* sub_0000000145218E50(Object_145170EE0* pArg1, Object_145170EE0_1* pArg2)
{
    if (pArg1->p08)
    {
        Object_145170EE0_1 tLocal1;
        sub_0000000145211000(&tLocal1, *pArg1->p08, pArg1->p08, &pArg1->p08[pArg1->n00]);
        if (!tLocal1.p00)
            sub_0000000145213020(&tLocal1);
        *pArg2 = tLocal1;
        return pArg2;
    }
    else
    {
        sub_0000000145211000(pArg2, nullptr, &pArg1->p08[pArg1->n00], &pArg1->p08[pArg1->n00]);
        return pArg2;
    }
}

}
namespace dbg_1452197B0 {
struct Object_140E9CB70;
struct Object_140E9CB70
{
    unsigned long long n00;             // 0x00
    void* p08;                          // 0x08
};

static __forceinline void* sub_0000000145211000(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_145211000::sub_0000000145211000((dbg_145211000::Object_1403554F0*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline void* sub_00000001452197B0(Object_140E9CB70* pArg1, void* pArg2)
{
    sub_0000000145211000(pArg2, 0, (void**)pArg1->p08 + (pArg1->n00), (void**)pArg1->p08 + (pArg1->n00));
    return pArg2;
}

}
struct Object_14520A340;
struct Object_14520A340_1;
struct Object_14520A340_2;
struct Object_14520A340_3;
struct Object_14520A4F0;
struct Object_14520A340_3
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};
struct Object_14520A340_2
{
    void* _unk0x00[3];
};
struct Object_14520A340_1
{
    void* _unk0x00[3];
};
struct Object_14520A340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void*, void*);
    virtual void Slot6(void*, void*);
};
struct Object_14520A4F0
{
    char _unk0x00[0x48];
    Object_14520A340 t48;                   // 0x48
    char _unk0x50[0x30];
    unsigned char n80;                      // 0x80
    char _unk0x81[0x2E8];
    unsigned char n369;                     // 0x369
};

static __forceinline void* sub_0000000143C60060(int a0, int a1) { return (void*)dbg_143C60060::sub_0000000143C60060(a0, a1); }
static __forceinline void sub_000000014520A4F0(Object_14520A4F0* a0) { dbg_14520A4F0::sub_000000014520A4F0((dbg_14520A4F0::Object_14520A4F0*)a0); }
static __forceinline bool sub_0000000145212B40(void* a0, void* a1) { return dbg_145212B40::sub_0000000145212B40((void**)a0, (void**)a1); }
static __forceinline void* sub_0000000145212F10(void* a0) { return (void*)dbg_145212F10::sub_0000000145212F10((dbg_145212F10::Object_140388970**)a0); }
static __forceinline void* sub_0000000145213020(void* a0) { return (void*)dbg_145213020::sub_0000000145213020((dbg_145213020::Object_140388B30*)a0); }
static __forceinline void* sub_0000000145218E50(void* a0, void* a1) { return (void*)dbg_145218E50::sub_0000000145218E50((dbg_145218E50::Object_145170EE0*)a0, (dbg_145218E50::Object_145170EE0_1*)a1); }
static __forceinline void* sub_00000001452197B0(void* a0, void* a1) { return (void*)dbg_1452197B0::sub_00000001452197B0((dbg_1452197B0::Object_140E9CB70*)a0, (void*)a1); }

// 0x00000001412D8780
void sub_00000001412D8780(Object_14520A4F0* pArg1, int nArg2, int nArg3)
{
    unsigned char nLocal1 = pArg1->n369;
    pArg1->n369 = 0;
    sub_000000014520A4F0(pArg1);
    (&pArg1->t48)->Slot3();
    if (nLocal1)
        (&pArg1->t48)->Slot6(sub_0000000143C60060(nArg2, nArg3), (void*)"[INTERNAL] Logout after login was completed");
    else
        (&pArg1->t48)->Slot5(sub_0000000143C60060(nArg2, nArg3), (void*)"[INTERNAL] Disconnected from server before login was completed");
    void* pLocal2 = &pArg1->n80;
    Object_14520A340_1 tLocal3;
    sub_0000000145218E50(pLocal2, &tLocal3);
    Object_14520A340_2 tLocal4;
    sub_00000001452197B0(pLocal2, &tLocal4);
    for (; sub_0000000145212B40(&tLocal3, &tLocal4); sub_0000000145213020(&tLocal3))
    {
        Object_14520A340_3* pLocal5 = *(Object_14520A340_3**)sub_0000000145212F10(&tLocal3);
        if (pLocal5)
            pLocal5->Slot3();
    }
}
