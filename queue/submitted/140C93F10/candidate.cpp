// The row converter's body is written here because the caller keeps the job's second half in a register that the
// converter leaves alone, which the compiler can only know from the body. Its source is the one already matched.

namespace dbg_14033A3B0 {
static __forceinline void* ZoneScoped(void* pArg1, void* pArg2, unsigned char nArg3)
{
    return pArg1;
}

}
namespace dbg_14033AAB0 {
static __forceinline void sub_000000014033AAB0(void* pArg1)
{
}

}
namespace dbg_143F9B350 {
static __forceinline int sub_0000000143F9B350(int nArg1)
{
    nArg1 = nArg1 / 256;
    return nArg1 > 255 ? 255 : (nArg1 < 0 ? 0 : nArg1);
}

}
struct Object_143F9AAC0;
struct Object_143F9AAC0_1;
struct Object_143F9AAC0_2;
struct Object_143F9AAC0_3;
struct Object_143F9AAC0_4;
struct Object_143F9AAC0_5;
struct Object_143F9AAC0_6;
struct Object_143F9AAC0_7;
struct Object_143F9AAC0_8;
struct Object_143F9AAC0
{
    void* _unk0x00[3];
};
struct Object_143F9AAC0_1
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
    int n0C;                            // 0x0C
    Object_143F9AAC0_2* p10;            // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
};
struct Object_143F9AAC0_2
{
    char _unk0x00[0x30];
    long long a30[1];
};
struct Object_143F9AAC0_3
{
    unsigned char n00;                  // 0x00
};
struct Object_143F9AAC0_4
{
    unsigned char n00;                  // 0x00
};
struct Object_143F9AAC0_5
{
    unsigned char n00;                  // 0x00
};
struct Object_143F9AAC0_6
{
    int n00;                            // 0x00
    unsigned char n04;                  // 0x04
};
struct Object_143F9AAC0_7
{
    unsigned char n00;                  // 0x00
};
struct Object_143F9AAC0_8
{
    int n00;                            // 0x00
    unsigned char n04;                  // 0x04
};

extern char g_00000001489D7428[];
namespace tracy {
static __forceinline float ZoneScoped(void* a0, void* a1, unsigned char a2) { return (float)(unsigned long long)dbg_14033A3B0::ZoneScoped((void*)a0, (void*)a1, (unsigned char)a2); }
}
static __forceinline void sub_000000014033AAB0(void* a0) { dbg_14033AAB0::sub_000000014033AAB0((void*)a0); }
static __forceinline int sub_0000000143F9B350(int a0) { return dbg_143F9B350::sub_0000000143F9B350(a0); }

// 0x0000000140C93190
static __declspec(noinline) void sub_0000000140C93190(Object_143F9AAC0_1* pArg1, unsigned int nArg2, unsigned int nArg3)
{
    Object_143F9AAC0 tLocal1;
    tracy::ZoneScoped(&tLocal1, g_00000001489D7428, 1);
    unsigned int nLocal2 = nArg2;
    for (; nLocal2 < nArg3; ++nLocal2)
    {
        Object_143F9AAC0_6* pLocal3 = (Object_143F9AAC0_6*)((int*)pArg1->p00 + (pArg1->n0C * (nLocal2 * 2)));
        Object_143F9AAC0_8* pLocal4 = (Object_143F9AAC0_8*)((int*)pArg1->p00 + (pArg1->n0C * (nLocal2 * 2 + 1)));
        unsigned long long nLocal5 = pArg1->p10->a30[0] + (unsigned long long)(pArg1->n18 * (nLocal2 * 2));
        unsigned long long nLocal6 = pArg1->p10->a30[0] + (unsigned long long)(pArg1->n18 * (nLocal2 * 2 + 1));
        unsigned long long nLocal7 = pArg1->p10->a30[1] + (unsigned long long)(pArg1->n1C * nLocal2);
        unsigned long long nLocal8 = pArg1->p10->a30[2] + (unsigned long long)(pArg1->n20 * nLocal2);
        unsigned int nLocal9 = 0;
        for (; nLocal9 < pArg1->n08; ++nLocal9)
        {
            int nLocal10 = ((Object_143F9AAC0_3*)nLocal7)->n00 - 128;
            ++nLocal7;
            int nLocal11 = nLocal10;
            int nLocal12 = ((Object_143F9AAC0_4*)nLocal8)->n00 - 128;
            ++nLocal8;
            int nLocal13 = nLocal12;
            int nLocal14 = nLocal13 * 409 + 128;
            int nLocal15 = -(nLocal13 * 208) - nLocal11 * 100 + 128;
            int nLocal16 = nLocal11 * 516 + 128;
            int nLocal17 = (((Object_143F9AAC0_5*)nLocal5)->n00 - 16) * 298;
            ++nLocal5;
            int nLocal18 = nLocal17;
            int nLocal19 = sub_0000000143F9B350(nLocal18 + nLocal14);
            int nLocal20 = sub_0000000143F9B350(nLocal18 + nLocal15);
            int nLocal21 = sub_0000000143F9B350(nLocal18 + nLocal16);
            int nLocal22 = 255;
            pLocal3->n00 = (unsigned int)nLocal19 | (unsigned int)nLocal20 << 8 | (unsigned int)nLocal21 << 16 | 0xFF000000u;
            pLocal3 = (Object_143F9AAC0_6*)(&pLocal3->n04);
            int nLocal23 = (((Object_143F9AAC0_7*)nLocal6)->n00 - 16) * 298;
            ++nLocal6;
            nLocal18 = nLocal23;
            nLocal19 = sub_0000000143F9B350(nLocal18 + nLocal14);
            nLocal20 = sub_0000000143F9B350(nLocal18 + nLocal15);
            nLocal21 = sub_0000000143F9B350(nLocal18 + nLocal16);
            nLocal22 = 255;
            pLocal4->n00 = (unsigned int)nLocal19 | (unsigned int)nLocal20 << 8 | (unsigned int)nLocal21 << 16 | 0xFF000000u;
            pLocal4 = (Object_143F9AAC0_8*)(&pLocal4->n04);
            int nLocal24 = (((Object_143F9AAC0_5*)nLocal5)->n00 - 16) * 298;
            ++nLocal5;
            nLocal18 = nLocal24;
            nLocal19 = sub_0000000143F9B350(nLocal18 + nLocal14);
            nLocal20 = sub_0000000143F9B350(nLocal18 + nLocal15);
            nLocal21 = sub_0000000143F9B350(nLocal18 + nLocal16);
            nLocal22 = 255;
            pLocal3->n00 = (unsigned int)nLocal19 | (unsigned int)nLocal20 << 8 | (unsigned int)nLocal21 << 16 | 0xFF000000u;
            pLocal3 = (Object_143F9AAC0_6*)(&pLocal3->n04);
            int nLocal25 = (((Object_143F9AAC0_7*)nLocal6)->n00 - 16) * 298;
            ++nLocal6;
            nLocal18 = nLocal25;
            nLocal19 = sub_0000000143F9B350(nLocal18 + nLocal14);
            nLocal20 = sub_0000000143F9B350(nLocal18 + nLocal15);
            nLocal21 = sub_0000000143F9B350(nLocal18 + nLocal16);
            nLocal22 = 255;
            pLocal4->n00 = (unsigned int)nLocal19 | (unsigned int)nLocal20 << 8 | (unsigned int)nLocal21 << 16 | 0xFF000000u;
            pLocal4 = (Object_143F9AAC0_8*)(&pLocal4->n04);
        }
    }
    sub_000000014033AAB0(&tLocal1);
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// What a slice does: turns the rows of its share and takes itself off the count of slices still running.
struct Work_140C93F10
{
    Object_143F9AAC0_1* pContext;       // 0x00
    long volatile* pPending;            // 0x08
    unsigned long long nCount;          // 0x10

    __forceinline void operator()(unsigned int nIndex) const
    {
        const unsigned long long nBegin = nIndex * (unsigned int)nCount, nEnd = nBegin + (unsigned int)nCount;
        sub_0000000140C93190(pContext, (unsigned int)nBegin, (unsigned int)nEnd);
        _InterlockedExchangeAdd(pPending, -1);
    }
};
struct Slice_140C93F10
{
    unsigned int nIndex;                // 0x00
    Work_140C93F10 tWork;               // 0x08
};
struct Job_140C93F10
{
    void* pVtbl;                        // 0x00
    Slice_140C93F10 tSlice;             // 0x08
};
// Runs one slice of the rows.
// 0x0000000140C93F10
bool sub_0000000140C93F10(Job_140C93F10* pJob)
{
    const Slice_140C93F10 tSlice(pJob->tSlice);
    const Slice_140C93F10* pSlice = &tSlice;
    pSlice->tWork(pSlice->nIndex);
    return true;
}
