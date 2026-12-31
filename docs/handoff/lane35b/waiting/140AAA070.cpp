// The Debug build's source for this function (Iblis-2R-Debug 0x1405DED50) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_14033E410 {
static __forceinline bool sub_000000014033E410(char cArg1, char cArg2)
{
    return cArg1 == cArg2;
}

}
namespace dbg_140338EB0 {
struct Object_140338EB0;
struct Object_140338EB0
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_000000014033E410(char a0, char a1) { return dbg_14033E410::sub_000000014033E410(a0, a1); }

static __forceinline void* sub_0000000140338EB0(void* pArg1, unsigned long long nArg2, void* pArg3, void* pArg4, unsigned long long nArg5)
{
    if (pArg4 > (void*)nArg2)
    {
        return (void*)0xFFFFFFFFFFFFFFFFULL;
    }
    if (!nArg5)
    {
        return pArg4;
    }
    unsigned long long nLocal1 = (unsigned long long)pArg4;
    for (; nLocal1 + nArg5 <= nArg2; ++nLocal1)
    {
        unsigned long long nLocal2 = 0;
        for (; nLocal2 < nArg5; ++nLocal2)
        {
            if (!sub_000000014033E410((char)((unsigned char*)pArg1)[(nLocal1 + nLocal2)], (char)((Object_140338EB0*)((char*)pArg3 + nLocal2))->n00))
            {
                goto L_338F8B;
            }
        }
        return (void*)nLocal1;
L_338F8B:;
    }
    return (void*)0xFFFFFFFFFFFFFFFFULL;
}

}
namespace dbg_140397DD0 {
struct Object_140397DD0;
struct Object_140397DD0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

static __forceinline void* sub_0000000140338EB0(void* a0, void* a1, void* a2, void* a3, void* a4) { return (void*)dbg_140338EB0::sub_0000000140338EB0((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2, (void*)a3, (unsigned long long)(unsigned long long)a4); }

static __forceinline void* sub_0000000140397DD0(Object_140397DD0* pArg1, unsigned char nArg2, void* pArg3)
{
    return sub_0000000140338EB0(pArg1->p00, pArg1->p08, &nArg2, pArg3, (void*)1);
}

}
struct Object_1405DED50;
struct Object_1405DED50_1;
struct Object_1405DED50
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};
struct Object_1405DED50_1
{
    char _unk0x00[0x8];
    unsigned long long n08;             // 0x08
};

static __forceinline void* sub_0000000140397DD0(void* a0, unsigned char a1, void* a2) { return (void*)dbg_140397DD0::sub_0000000140397DD0((dbg_140397DD0::Object_140397DD0*)a0, (unsigned char)a1, (void*)a2); }
struct String_1400357E0;
String_1400357E0* sub_0000000140AAA150(String_1400357E0*, unsigned long long, unsigned long long, unsigned long long, char);   // 0x0000000140AAA150
static __forceinline void* Call_sub_0000000140AAA150(void* a0, void* a1, void* a2, void* a3, unsigned char a4) { return (void*)sub_0000000140AAA150((String_1400357E0*)a0, (unsigned long long)(unsigned long long)a1, (unsigned long long)(unsigned long long)a2, (unsigned long long)(unsigned long long)a3, (char)a4); }

// 0x0000000140AAA070
void* sub_0000000140AAA070(Object_1405DED50_1* pArg1, unsigned char nArg2, unsigned char nArg3)
{
    Object_1405DED50* pLocal1 = (Object_1405DED50*)sub_0000000140397DD0(pArg1, nArg2, 0);
    for (; (void*)pLocal1 <= (void*)pArg1->n08; pLocal1 = (Object_1405DED50*)sub_0000000140397DD0(pArg1, nArg2, &pLocal1->n01))
    {
        Call_sub_0000000140AAA150(pArg1, pLocal1, nullptr, nullptr, nArg3);
    }
    return pArg1;
}
