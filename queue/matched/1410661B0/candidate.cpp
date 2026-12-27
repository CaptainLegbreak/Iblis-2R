// The Debug build's source for this function (Iblis-2R-Debug 0x144824880) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_14482B730 {
struct Object_1403554F0;
struct Object_1403554F0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

static __forceinline void* sub_000000014482B730(Object_1403554F0* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = pArg3;
    pArg1->p10 = pArg4;
    return pArg1;
}

}
namespace dbg_14482B790 {
static __forceinline void* sub_000000014482B730(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14482B730::sub_000000014482B730((dbg_14482B730::Object_1403554F0*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline void* sub_000000014482B790(void* pThis, void* p1, void* p2, void* p3)
{
    sub_000000014482B730(pThis, p1, p2, p3);
    return pThis;
}

}
namespace dbg_14482EE90 {
struct Object_140E9CB70;
struct Object_140E9CB70
{
    unsigned long long n00;             // 0x00
    void* p08;                          // 0x08
};

static __forceinline void* sub_000000014482B790(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14482B790::sub_000000014482B790((void*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline void* sub_000000014482EE90(Object_140E9CB70* pArg1, void* pArg2)
{
    sub_000000014482B790(pArg2, 0, (void**)pArg1->p08 + (pArg1->n00), (void**)pArg1->p08 + (pArg1->n00));
    return pArg2;
}

}
namespace dbg_14482D030 {
static __forceinline bool sub_000000014482D030(void** pArg1, void** pArg2)
{
    return *pArg1 != *pArg2;
}

}
namespace dbg_144828E30 {
static __forceinline void* sub_0000000144828E30(void* pValue)
{
    return pValue;
}

}
namespace dbg_14482D100 {
struct Object_1403574F0;
struct Object_1403574F0
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_0000000144828E30(void* a0) { return (void*)dbg_144828E30::sub_0000000144828E30((void*)a0); }

static __forceinline void* sub_000000014482D100(Object_1403574F0** pArg1)
{
    return sub_0000000144828E30(&(*pArg1)->n08);
}

}
namespace dbg_14482D150 {
#define BC_ASSERT(...) ((void)0)
struct sub_000000014482D150_Object;

struct sub_000000014482D150_UniquePtr
{
    sub_000000014482D150_Object* m_pointer;                   // +0x00

    sub_000000014482D150_Object* operator->() const;
};

__forceinline sub_000000014482D150_Object* sub_000000014482D150_UniquePtr::operator->() const
{
    BC_ASSERT(m_pointer);
    return m_pointer;
}
#undef BC_ASSERT
}
namespace dbg_14482D230 {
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

static __forceinline void* sub_000000014482D230(Object_140388B30* pArg1)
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
namespace dbg_14482EC40 {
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

static __forceinline void* sub_000000014482B790(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14482B790::sub_000000014482B790((void*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_000000014482D230(void* a0) { return (void*)dbg_14482D230::sub_000000014482D230((dbg_14482D230::Object_140388B30*)a0); }

static __forceinline void* sub_000000014482EC40(Object_145170EE0* pArg1, Object_145170EE0_1* pArg2)
{
    if (pArg1->p08)
    {
        Object_145170EE0_1 tLocal1;
        sub_000000014482B790(&tLocal1, *pArg1->p08, pArg1->p08, &pArg1->p08[pArg1->n00]);
        if (!tLocal1.p00)
            sub_000000014482D230(&tLocal1);
        *pArg2 = tLocal1;
        return pArg2;
    }
    else
    {
        sub_000000014482B790(pArg2, nullptr, &pArg1->p08[pArg1->n00], &pArg1->p08[pArg1->n00]);
        return pArg2;
    }
}

}
struct Object_144824880;
struct Object_144824880_1;
struct Object_144824880_2;
struct Object_144824880_3;
struct Object_144824880_4;
struct Object_144824880_5;
struct Object_14482EE90_This;
struct Object_14482F130_Arg3;
struct Object_14482F130_Arg3
{
    char _unk0x00[0x18];
};
struct Object_14482EE90_This
{
    __forceinline void* sub_000000014482EE90(void* a0) { return (void*)dbg_14482EE90::sub_000000014482EE90((dbg_14482EE90::Object_140E9CB70*)this, (void*)a0); }
    char _unk0x00[0x8];
};
struct Object_144824880_5
{
    void* _unk0x00[3];
};
struct Object_144824880_4
{
    char _unk0x00[0xF0];
    unsigned char nF0;                      // 0xF0
};
struct Object_144824880_3
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};
struct Object_144824880_2
{
    void* _unk0x00[3];
};
struct Object_144824880_1
{
    void* _unk0x00[3];
};
struct Object_144824880
{
    char _unk0x00[0x28];
    unsigned char n28;                      // 0x28
};

static __forceinline bool sub_000000014482D030(void* a0, void* a1) { return dbg_14482D030::sub_000000014482D030((void**)a0, (void**)a1); }
static __forceinline void* sub_000000014482D100(void* a0) { return (void*)dbg_14482D100::sub_000000014482D100((dbg_14482D100::Object_1403574F0**)a0); }
static __forceinline void* sub_000000014482D150(void* a0) { return (void*)((dbg_14482D150::sub_000000014482D150_UniquePtr*)a0)->operator->(); }
static __forceinline void* sub_000000014482D230(void* a0) { return (void*)dbg_14482D230::sub_000000014482D230((dbg_14482D230::Object_140388B30*)a0); }
static __forceinline void* sub_000000014482EC40(void* a0, void* a1) { return (void*)dbg_14482EC40::sub_000000014482EC40((dbg_14482EC40::Object_145170EE0*)a0, (dbg_14482EC40::Object_145170EE0_1*)a1); }
void* sub_00000001410663F0(void*, void*, Object_14482F130_Arg3);   // 0x00000001410663F0
// iblis: differs the debug build's source gives it this prototype

// 0x00000001410661B0
void sub_00000001410661B0(Object_144824880* pArg1)
{
    void* pLocal1 = &pArg1->n28;
    Object_144824880_1 tLocal2;
    sub_000000014482EC40(pLocal1, &tLocal2);
    Object_144824880_2 tLocal3;
    while (sub_000000014482D030(&tLocal2, ((Object_14482EE90_This*)(&pArg1->n28))->sub_000000014482EE90(&tLocal3)))
    {
        if (((Object_144824880_4*)sub_000000014482D150(&((Object_144824880_3*)sub_000000014482D100(&tLocal2))->n08))->nF0)
        {
            void* pLocal4 = &pArg1->n28;
            Object_144824880_1 tLocal5;
            tLocal5 = tLocal2;
            Object_144824880_5 tLocal6;
            tLocal2 = *(Object_144824880_1*)sub_00000001410663F0(pLocal4, &tLocal6, *(Object_14482F130_Arg3*)(&tLocal5));
        }
        else
            sub_000000014482D230(&tLocal2);
    }
}
