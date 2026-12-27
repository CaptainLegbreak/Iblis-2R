// The Debug build's source for this function (Iblis-2R-Debug 0x14323D640) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_1431FCE20 {
typedef void* (*Fn_1431FCE20)(void*, int);
struct Object_1431FCE20;
struct Object_1431FCE20
{
    char _unk0x00[0x8];
    Fn_1431FCE20 p08;                       // 0x08
};

static __forceinline void* sub_00000001431FCE20(Object_1431FCE20* pArg1, int nArg2, int* pArg3)
{
    int nLocal1 = 0;
    void* pLocal2 = nullptr;
    if (nArg2 > 0)
    {
        pLocal2 = pArg1->p08(pArg1, nArg2);
        if (!pLocal2)
            nLocal1 = 64;
    }
    else if (nArg2 < 0)
        nLocal1 = 6;
    *pArg3 = nLocal1;
    return pLocal2;
}

}
namespace dbg_1431FCDB0 {
struct Object_1431FCE20;
struct Object_1431FCDB0;
struct Object_1431FCDB0
{
    int n00;                            // 0x00
};

static __forceinline void* sub_00000001431FCE20(Object_1431FCE20* a0, int a1, int* a2) { return (void*)dbg_1431FCE20::sub_00000001431FCE20((dbg_1431FCE20::Object_1431FCE20*)a0, a1, (int*)a2); }
extern "C" void* memset(void*, int, unsigned long long);

static __forceinline void* sub_00000001431FCDB0(void* pArg1, int nArg2, Object_1431FCDB0* pArg3)
{
    int nLocal2;
    void* pLocal1 = sub_00000001431FCE20((Object_1431FCE20*)pArg1, nArg2, &nLocal2);
    if (!nLocal2 && nArg2 > 0)
    {
        memset(pLocal1, 0, (long long)nArg2);
    }
    pArg3->n00 = nLocal2;
    return pLocal1;
}

}
namespace dbg_1431FD090 {
typedef void (*Fn_1431FD090)(void*, void*);
struct Object_1431FD090;
struct Object_1431FD090
{
    char _unk0x00[0x10];
    Fn_1431FD090 p10;                       // 0x10
};

static __forceinline void sub_00000001431FD090(Object_1431FD090* pArg1, void* pArg2)
{
    if (pArg2)
        pArg1->p10(pArg1, pArg2);
}

}
namespace dbg_1432429E0 {
struct Object_1432429E0;
struct Object_1432429E0
{
    long long n00;                          // 0x00
    char _unk0x08[0x14];
    int n1C;                                // 0x1C
    char _unk0x20[0x8];
    long long* p28;                         // 0x28
};

static __forceinline void sub_00000001432429E0(Object_1432429E0* pArg1, long long nArg2)
{
    long long nLocal1 = pArg1->n00 - nArg2;
    long long* pLocal2 = pArg1->p28;
    for (long long* pLocal3 = &pLocal2[pArg1->n1C]; pLocal2 < pLocal3; ++pLocal2)
    {
        if (pLocal2[0] != 0)
            pLocal2[0] += nLocal1;
    }
}

}
namespace dbg_143242A90 {
struct Object_1431FD090;
struct Object_143242A90;
struct Object_143242A90
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    long long n10;                          // 0x10
    char _unk0x18[0x20];
    Object_1431FD090* p38;                  // 0x38
};

static __forceinline void* sub_00000001431FCDB0(void* a0, int a1, void* a2) { return (void*)dbg_1431FCDB0::sub_00000001431FCDB0((void*)a0, a1, (dbg_1431FCDB0::Object_1431FCDB0*)a2); }
static __forceinline void sub_00000001431FD090(Object_1431FD090* a0, void* a1) { dbg_1431FD090::sub_00000001431FD090((dbg_1431FD090::Object_1431FD090*)a0, (void*)a1); }
static __forceinline void sub_00000001432429E0(void* a0, void* a1) { dbg_1432429E0::sub_00000001432429E0((dbg_1432429E0::Object_1432429E0*)a0, (long long)(unsigned long long)a1); }

static __forceinline int sub_0000000143242A90(Object_143242A90* pArg1, long long nArg2)
{
    Object_1431FD090* pLocal1 = pArg1->p38;
    void* pLocal2 = pArg1->p00;
    int nLocal3;
    pArg1->p00 = sub_00000001431FCDB0(pLocal1, (int)nArg2, &nLocal3);
    if (nLocal3 != 0)
    {
        pArg1->p00 = pLocal2;
        return nLocal3;
    }
    if (pLocal2)
    {
        memcpy(pArg1->p00, pLocal2, pArg1->n10);
        sub_00000001432429E0(pArg1, pLocal2);
        do
        {
            sub_00000001431FD090(pLocal1, pLocal2);
            pLocal2 = nullptr;
        } while (0);
    }
    pArg1->n10 = nArg2;
    return 0;
}

}
struct Object_143242A90;
struct Object_14323D640;
struct Object_14323D640_1;
struct Object_14323D640
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
    void* p10;                          // 0x10
    char _unk0x18[0x4];
    int n1C;                            // 0x1C
    char _unk0x20[0x8];
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};
struct Object_14323D640_1
{
    char _unk0x00[0x3FF];
    unsigned char n3FF;                 // 0x3FF
};

static __forceinline int sub_0000000143242A90(Object_143242A90* a0, long long a1) { return dbg_143242A90::sub_0000000143242A90((dbg_143242A90::Object_143242A90*)a0, (long long)a1); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

// 0x000000014097ED30
int sub_000000014097ED30(Object_14323D640* pArg1, int nArg2, void* pArg3, unsigned int nArg4)
{
    if (nArg2 < 0 || nArg2 >= pArg1->n1C)
    {
        do
        {
        } while (false);
        return 6;
    }
    if ((void*)(pArg1->n08 + (unsigned long long)nArg4) > pArg1->p10)
    {
        Object_14323D640_1* pLocal2 = (Object_14323D640_1*)pArg1->p10;
        long long nLocal3 = (char*)pArg3 - (char*)pArg1->p00;
        if (nLocal3 < 0 || (void*)nLocal3 >= pArg1->p10)
        {
            nLocal3 = -1;
        }
        while ((void*)pLocal2 < (void*)(pArg1->n08 + (unsigned long long)nArg4))
        {
            pLocal2 = (Object_14323D640_1*)((char*)pLocal2 + ((unsigned long long)pLocal2 >> 2) + 1);
            pLocal2 = (Object_14323D640_1*)((long long)(&pLocal2->n3FF) & 0xFFFFFFFFFFFFFC00ULL);
        }
        int nLocal1 = sub_0000000143242A90((Object_143242A90*)pArg1, (long long)pLocal2);
        if (nLocal1)
        {
            return nLocal1;
        }
        if (nLocal3 >= 0)
        {
            pArg3 = (char*)pArg1->p00 + nLocal3;
        }
    }
    ((long long*)pArg1->p28)[nArg2] = (long long)((char*)pArg1->p00 + pArg1->n08);
    ((int*)pArg1->p30)[nArg2] = nArg4;
    memcpy((char*)pArg1->p00 + pArg1->n08, pArg3, (unsigned long long)nArg4);
    pArg1->n08 += (unsigned long long)nArg4;
    return 0;
}
