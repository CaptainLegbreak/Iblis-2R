// The Debug build's source for this function (Iblis-2R-Debug 0x141A26660) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
struct IMkvReader_140768700;
struct Object_141A15C20;
struct Object_141A15DE0;
struct Object_141A27120;
struct Object_141A27520;
struct Object_141A27520_2;
struct Object_141A27520_3;
struct Object_141A26660;
struct Object_141A26660_1;
struct Object_141A26660_2;
struct Object_141A26660_3;
struct Object_141A26660_4;
struct Object_141A26660_5;
struct Object_141A26660
{
    Object_141A26660_1* p00;            // 0x00
    long long n08;                      // 0x08
    char _unk0x10[0x8];
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    long long n28;                      // 0x28
    void* p30;                          // 0x30
    char _unk0x38[0x4];
    int n3C;                            // 0x3C
};
struct Object_141A26660_1
{
    void* p00;                          // 0x00
};
struct Object_141A26660_2
{
    Object_141A26660_4* p00;            // 0x00
};
struct Object_141A26660_3
{
    int n00;                            // 0x00
};
struct Object_141A26660_4
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};
struct Object_141A26660_5
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};
struct Interface_141A26660
{
    virtual void vf0();
    virtual int vf1(void*, void*);
};
struct Interface_141A26660_1
{
    virtual void vf0();
    virtual void* vf1();
};

long long sub_0000000140768700(IMkvReader_140768700*, long long, long&);   // 0x0000000140768700
struct IMkvReader;
long long ReadUInt(IMkvReader*, long long, long&);   // 0x00000001407684E0
static __forceinline void* Call_ReadUInt(void* a0, long long a1, Object_141A15C20* a2) { return (void*)(unsigned long long)ReadUInt((IMkvReader*)a0, (long long)a1, *(long*)a2); }
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600*, long long, int*);   // 0x0000000140768600
static __forceinline void* Call_sub_0000000140768600(void* a0, void* a1, Object_141A15DE0* a2) { return (void*)(unsigned long long)sub_0000000140768600((Stream_140768600*)a0, (long long)(unsigned long long)a1, (int*)a2); }
struct Cluster_14076F7C0;
long sub_000000014076F7C0(Cluster_14076F7C0*, long long&, long&);   // 0x000000014076F7C0
static __forceinline int Call_sub_000000014076F7C0(void* a0, void* a1, void* a2) { return (int)sub_000000014076F7C0((Cluster_14076F7C0*)a0, *(long long*)a1, *(long*)a2); }
struct Cluster_14076FF00;
long sub_14076FF00(Cluster_14076FF00*, long long, long long&, long&);   // 0x000000014076FF00
static __forceinline int Call_sub_14076FF00(Object_141A27120* a0, long long a1, long long* a2, int* a3) { return (int)sub_14076FF00((Cluster_14076FF00*)a0, (long long)a1, *(long long*)a2, *(long*)a3); }
int sub_00000001407700A0(Object_141A27520_2*, void*, Object_141A27520*, Object_141A27520_3*);   // 0x00000001407700A0

// 0x000000014076FB90
int sub_000000014076FB90(Object_141A26660* pArg1, Object_141A26660_2* pArg2, Object_141A26660_3* pArg3)
{
    int nLocal1 = Call_sub_000000014076F7C0(pArg1, pArg2, pArg3);
    if (nLocal1 < 0)
    {
        return nLocal1;
    }
    if ((long long)pArg1->p18 < pArg1->n08 || pArg1->n28 < 0)
    {
        return -1;
    }
    void* pLocal2 = (long long)pArg1->p20 < 0 ? (void*)0xFFFFFFFFFFFFFFFFULL : (void*)(pArg1->n08 + (long long)pArg1->p20);
    if ((long long)pLocal2 >= 0 && (long long)pArg1->p18 >= (long long)pLocal2)
    {
        return 1;
    }
    void* pLocal3 = pArg1->p00->p00;
    void* pLocal4;
    long long nLocal5;
    nLocal1 = ((Interface_141A26660*)pLocal3)->vf1(&pLocal4, &nLocal5);
    if (nLocal1 < 0)
    {
        return nLocal1;
    }
    if ((long long)pLocal4 >= 0 && nLocal5 > (long long)pLocal4)
    {
        return -2;
    }
    pArg2->p00 = (Object_141A26660_4*)pArg1->p18;
    for (;;)
    {
        if ((long long)pLocal2 >= 0 && (long long)pArg2->p00 >= (long long)pLocal2)
        {
            break;
        }
        if ((long long)pLocal4 >= 0 && (long long)pArg2->p00 >= (long long)pLocal4)
        {
            if ((long long)pArg1->p20 < 0)
            {
                pArg1->p20 = (char*)pArg2->p00 - pArg1->n08;
            }
            break;
        }
        if ((long long)(&pArg2->p00->n01) > nLocal5)
        {
            pArg3->n00 = 1;
            return -3;
        }
        long long nLocal6 = sub_0000000140768700((IMkvReader_140768700*)pLocal3, (long long)pArg2->p00, *(long*)pArg3);
        if (nLocal6 < 0)
        {
            return *(int*)((char*)&nLocal6 + 0);
        }
        if (nLocal6 > 0)
        {
            return -3;
        }
        if ((long long)pLocal2 >= 0 && (long long)((char*)pArg2->p00 + pArg3->n00) > (long long)pLocal2)
        {
            return -2;
        }
        if ((long long)((char*)pArg2->p00 + pArg3->n00) > nLocal5)
        {
            return -3;
        }
        void* pLocal7 = Call_sub_0000000140768600(pLocal3, pArg2->p00, (Object_141A15DE0*)pArg3);
        if ((long long)pLocal7 < 0)
        {
            return -2;
        }
        if (pLocal7 == (void*)0x1F43B675 || pLocal7 == (void*)0x1C53BB6B)
        {
            if ((long long)pArg1->p20 < 0)
            {
                pArg1->p20 = (char*)pArg2->p00 - pArg1->n08;
            }
            break;
        }
        pArg2->p00 = (Object_141A26660_4*)((char*)pArg2->p00 + pArg3->n00);
        if ((long long)(&pArg2->p00->n01) > nLocal5)
        {
            pArg3->n00 = 1;
            return -3;
        }
        nLocal6 = sub_0000000140768700((IMkvReader_140768700*)pLocal3, (long long)pArg2->p00, *(long*)pArg3);
        if (nLocal6 < 0)
        {
            return *(int*)((char*)&nLocal6 + 0);
        }
        if (nLocal6 > 0)
        {
            return -3;
        }
        if ((long long)pLocal2 >= 0 && (long long)((char*)pArg2->p00 + pArg3->n00) > (long long)pLocal2)
        {
            return -2;
        }
        if ((long long)((char*)pArg2->p00 + pArg3->n00) > nLocal5)
        {
            return -3;
        }
        void* pLocal8 = Call_ReadUInt(pLocal3, (long long)pArg2->p00, (Object_141A15C20*)pArg3);
        if ((long long)pLocal8 < 0)
        {
            return *(int*)((char*)&pLocal8 + 0);
        }
        unsigned long long nLocal9;
        if (pLocal8 == (void*)(nLocal9 = (1ULL << pArg3->n00 * 7) - 1))
        {
            return -2;
        }
        pArg2->p00 = (Object_141A26660_4*)((char*)pArg2->p00 + pArg3->n00);
        if ((long long)pLocal2 >= 0 && (long long)pArg2->p00 > (long long)pLocal2)
        {
            return -2;
        }
        if (!pLocal8)
        {
            continue;
        }
        long long nLocal10 = (long long)pArg2->p00 + (long long)pLocal8;
        if ((long long)pLocal2 >= 0)
        {
            if (nLocal10 > (long long)pLocal2)
            {
                if (pLocal7 == (void*)160 || pLocal7 == (void*)163)
                {
                    return -2;
                }
                pArg2->p00 = (Object_141A26660_4*)pLocal2;
                break;
            }
        }
        else
        {
            if ((long long)pLocal4 >= 0 && nLocal10 > (long long)pLocal4)
            {
                pArg2->p00 = (Object_141A26660_4*)pLocal4;
                if ((long long)pArg1->p20 < 0)
                {
                    pArg1->p20 = (char*)pArg2->p00 - pArg1->n08;
                }
                break;
            }
            else
            {
                if (nLocal10 > nLocal5)
                {
                    pArg3->n00 = *(int*)((char*)&pLocal8 + 0);
                    return -3;
                }
            }
        }
        void* pLocal11 = pArg1;
        if (pLocal7 == (void*)160)
        {
            return sub_00000001407700A0((Object_141A27520_2*)pLocal11, pLocal8, (Object_141A27520*)pArg2, (Object_141A27520_3*)pArg3);
        }
        if (pLocal7 == (void*)163)
        {
            return Call_sub_14076FF00((Object_141A27120*)pLocal11, (long long)pLocal8, (long long*)pArg2, (int*)pArg3);
        }
        pArg2->p00 = (Object_141A26660_4*)((long long)pArg2->p00 + (long long)pLocal8);
        if ((long long)pLocal2 >= 0 && (long long)pArg2->p00 > (long long)pLocal2)
        {
            return -2;
        }
    }
    if ((long long)pArg1->p20 < 1)
    {
        return -2;
    }
    pArg1->p18 = pArg2->p00;
    if ((long long)pLocal2 >= 0 && (long long)pArg1->p18 > (long long)pLocal2)
    {
        return -2;
    }
    if (pArg1->n3C > 0)
    {
        int nLocal12 = pArg1->n3C - 1;
        void* pLocal13 = (void*)((long long*)pArg1->p30)[nLocal12];
        if (!pLocal13)
        {
            return -1;
        }
        Object_141A26660_5* pLocal14 = (Object_141A26660_5*)((Interface_141A26660_1*)pLocal13)->vf1();
        if (!pLocal14)
        {
            return -1;
        }
        void* pLocal15 = pLocal14->p00;
        if ((long long)pLocal4 >= 0 && (long long)pLocal15 > (long long)pLocal4)
        {
            return -1;
        }
        unsigned long long nLocal16 = (unsigned long long)pLocal14->p08;
        void* pLocal17 = (char*)pLocal15 + nLocal16;
        if ((long long)pLocal2 >= 0 && (long long)pLocal17 > (long long)pLocal2)
        {
            return -2;
        }
        if ((long long)pLocal4 >= 0 && (long long)pLocal17 > (long long)pLocal4)
        {
            return -1;
        }
    }
    return 1;
}
