// The Debug build's source for this function (Iblis-2R-Debug 0x143526A90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143527150 {
static __forceinline int sub_0000000143527150(int* pArg1)
{
    return *pArg1;
}

}
namespace dbg_143527820 {
static __forceinline long long sub_0000000143527820(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140335550 {
static __forceinline void* sub_0000000140335550(void* pUnused0, void* pValue)
{
    return pValue;
}

}
namespace dbg_1435279E0 {
typedef void* (*Fn_1435279E0)(void*, void*, void*, int);
struct IAllocator_415AEB00;
struct Object_1435279E0;
struct Object_1435279E0_1;
struct Object_1435279E0_1
{
    char _unk0x00[0x10];
    Fn_1435279E0 p10;                       // 0x10
};
struct Object_1435279E0
{
    unsigned int n00;                       // 0x00
    char _unk0x04[0x4];
    void* p08;                              // 0x08
    unsigned int n10;                       // 0x10
};
struct IAllocator_415AEB00
{
    Object_1435279E0_1* pVtbl;              // 0x00
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

static __forceinline void sub_00000001435279E0(Object_1435279E0* pArg1, unsigned int nArg2)
{
    for (unsigned int nLocal1 = 0; nLocal1 < pArg1->n00; ++nLocal1)
    {
    }
    if (nArg2 == pArg1->n00)
        return;
    pArg1->n10 = nArg2;
    if (pArg1->p08 || nArg2 != 0)
    {
        IAllocator_415AEB00* pLocal2 = sub_0000000140B3AC60();
        pArg1->p08 = pLocal2->pVtbl->p10(pLocal2, pArg1->p08, (void*)((unsigned long long)nArg2 << 2), 16);
    }
}

}
namespace dbg_143528530 {
struct Object_1435279E0;
struct Object_143528530;
struct Object_143528530_1;
struct Object_143528530
{
    unsigned int n00;                   // 0x00
    char _unk0x04[0x4];
    void* p08;                          // 0x08
};
struct Object_143528530_1
{
    int n00;                            // 0x00
};

static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void sub_00000001435279E0(Object_1435279E0* a0, unsigned int a1) { dbg_1435279E0::sub_00000001435279E0((dbg_1435279E0::Object_1435279E0*)a0, (unsigned int)a1); }

static __forceinline void sub_0000000143528530(Object_143528530* pArg1, unsigned int count, void* data)
{
    sub_00000001435279E0((Object_1435279E0*)pArg1, count);
    unsigned int index = 0;
    for (; index < count; ++index)
    {
        Object_143528530_1* pLocal2 = (Object_143528530_1*)sub_0000000140335550((void*)4, (int*)pArg1->p08 + index);
        pLocal2->n00 = ((int*)data)[index];
    }
    pArg1->n00 = count;
}

}
namespace dbg_1435269F0 {
struct Object_1435269F0;
struct Object_1435269F0
{
    unsigned char n00;                      // 0x00
};

static __forceinline int sub_0000000143527150(void* a0) { return dbg_143527150::sub_0000000143527150((int*)a0); }
static __forceinline void* sub_0000000143527820(void* a0) { return (void*)(unsigned long long)dbg_143527820::sub_0000000143527820((char*)a0); }
static __forceinline void sub_0000000143528530(void* a0, int a1, void* a2) { dbg_143528530::sub_0000000143528530((dbg_143528530::Object_143528530*)a0, (unsigned int)a1, (void*)a2); }

static __forceinline void* sub_00000001435269F0(void* pArg1, void* pArg2)
{
    if (pArg1 != pArg2)
        sub_0000000143528530(pArg1, sub_0000000143527150(pArg2), &((Object_1435269F0*)sub_0000000143527820(pArg2))->n00);
    return pArg1;
}

}
namespace dbg_143526A60 {
static __forceinline void* sub_00000001435269F0(void* a0, void* a1) { return (void*)dbg_1435269F0::sub_00000001435269F0((void*)a0, (void*)a1); }

static __forceinline void* sub_0000000143526A60(void* pArg1, void* pArg2)
{
    sub_00000001435269F0(pArg1, pArg2);
    return pArg1;
}

}
struct Object_143526A90;
struct Object_143526A90_1;
struct Object_143526A90
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x17];
    int n18;                                // 0x18
};
struct Object_143526A90_1
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x17];
    int n18;                                // 0x18
};

static __forceinline void* sub_0000000143526A60(void* a0, void* a1) { return (void*)dbg_143526A60::sub_0000000143526A60((void*)a0, (void*)a1); }

// 0x0000000140AAFF60
void* sub_0000000140AAFF60(Object_143526A90* pArg1, Object_143526A90_1* pArg2)
{
    sub_0000000143526A60(&pArg1->n00, &pArg2->n00);
    pArg1->n18 = pArg2->n18;
    return pArg1;
}
