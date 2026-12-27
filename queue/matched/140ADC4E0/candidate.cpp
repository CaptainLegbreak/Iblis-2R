// The Debug build's source for this function (Iblis-2R-Debug 0x1435E2180) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1403361E0 {
void memset(void*, void*, void*);   // 0x00000001414E2C00
// iblis: differs the debug build's source gives it this prototype

static __forceinline void sub_00000001403361E0(void* dst, void* count)
{
    memset(dst, nullptr, count);
}

}
namespace dbg_140344000 {
static __forceinline void* sub_0000000140344000(unsigned int* pArg1, unsigned int* pArg2)
{
    unsigned int* pLocal1 = *pArg1 < *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
namespace dbg_14041A880 {
static __forceinline void sub_000000014041A880(void* pArg1)
{
}

}
namespace dbg_1435E1690 {
struct Object_1435E1590;
struct Object_1435E1590_1;
struct Object_1435E1590_2;
struct Object_1435E1590_3;
struct Object_1435E1590
{
    void* p00;                          // 0x00
};
struct Object_1435E1590_1
{
    void* p00;                          // 0x00
};
struct Object_1435E1590_2
{
    char _unk0x00[0x4C];
    unsigned char n4C;                  // 0x4C
};
struct Object_1435E1590_3
{
    Object_1435E1590_2* p00;            // 0x00
};

extern "C" int memcmp(const void*, const void*, unsigned long long);

static __forceinline bool sub_00000001435E1690(Object_1435E1590_3* pArg1, Object_1435E1590* pArg2, Object_1435E1590_1* pArg3)
{
    int nLocal1 = memcmp(pArg2->p00, pArg3->p00, (unsigned long long)(unsigned int)pArg1->p00->n4C);
    return nLocal1 > 0;
}

}
namespace dbg_1435E0480 {
static __forceinline void* sub_00000001435E0480(void* pValue)
{
    return pValue;
}

}
namespace dbg_1435DFD80 {
struct Object_140C01300;
struct Object_140C01300
{
    char _unk0x00[0x10];
};

static __forceinline bool sub_00000001435E1690(void* a0, void* a1, void* a2) { return dbg_1435E1690::sub_00000001435E1690((dbg_1435E1690::Object_1435E1590_3*)a0, (dbg_1435E1690::Object_1435E1590*)a1, (dbg_1435E1690::Object_1435E1590_1*)a2); }
static __forceinline void* sub_00000001435E0480(void* a0) { return (void*)dbg_1435E0480::sub_00000001435E0480((void*)a0); }

static __forceinline void sub_00000001435DFD80(Object_140C01300* pArg1, long long nArg2, long long nArg3, void* pArg4, void* pArg5)
{
    while (nArg3 > nArg2)
    {
        long long nLocal1 = nArg3 - 1 >> 1;
        if (!sub_00000001435E1690(&pArg5, &pArg1[nLocal1], pArg4))
            break;
        pArg1[nArg3] = *(Object_140C01300*)sub_00000001435E0480(&pArg1[nLocal1]);
        nArg3 = nLocal1;
    }
    pArg1[nArg3] = *(Object_140C01300*)sub_00000001435E0480(pArg4);
}

}
namespace dbg_1435E0070 {
struct Object_1435E1590;
struct Object_1435E1590_1;
struct Object_1435E1590_3;
struct Object_1435DFEA0;
struct Object_1435DFEA0_1;
struct Object_1435DFEA0
{
    long long _unk0x00[2];
};
struct Object_1435DFEA0_1
{
    long long _unk0x00[2];
};

static __forceinline void sub_00000001435DFD80(void* a0, void* a1, void* a2, void* a3, void* a4) { dbg_1435DFD80::sub_00000001435DFD80((dbg_1435DFD80::Object_140C01300*)a0, (long long)(unsigned long long)a1, (long long)(unsigned long long)a2, (void*)a3, (void*)a4); }
static __forceinline void* sub_00000001435E0480(void* a0) { return (void*)dbg_1435E0480::sub_00000001435E0480((void*)a0); }
static __forceinline bool sub_00000001435E1690(Object_1435E1590_3* a0, Object_1435E1590* a1, Object_1435E1590_1* a2) { return dbg_1435E1690::sub_00000001435E1690((dbg_1435E1690::Object_1435E1590_3*)a0, (dbg_1435E1690::Object_1435E1590*)a1, (dbg_1435E1690::Object_1435E1590_1*)a2); }

static __forceinline void sub_00000001435E0070(void* pArg1, unsigned long long nArg2, long long nArg3, void* pArg4, void* pArg5)
{
    void* pLocal1 = (void*)nArg2;
    long long nLocal2 = nArg2 * 2 + 2;
    while (nLocal2 < nArg3)
    {
        if (sub_00000001435E1690((Object_1435E1590_3*)(&pArg5), (Object_1435E1590*)(&((Object_1435DFEA0*)pArg1)[nLocal2]), (Object_1435E1590_1*)(&((Object_1435DFEA0*)pArg1)[(nLocal2 - 1)])))
        {
            --nLocal2;
        }
        *(Object_1435DFEA0_1*)((Object_1435DFEA0*)pArg1 + (nArg2)) = *(Object_1435DFEA0_1*)sub_00000001435E0480(&((Object_1435DFEA0*)pArg1)[nLocal2]);
        nArg2 = (unsigned long long)nLocal2;
        nLocal2 = nArg2 * 2 + 2;
    }
    if (nLocal2 == nArg3)
    {
        *(Object_1435DFEA0_1*)((Object_1435DFEA0*)pArg1 + (nArg2)) = *(Object_1435DFEA0_1*)sub_00000001435E0480(&((Object_1435DFEA0*)pArg1)[(nLocal2 - 1)]);
        nArg2 = nLocal2 - 1;
    }
    sub_00000001435DFD80(pArg1, pLocal1, (void*)nArg2, sub_00000001435E0480(pArg4), pArg5);
}

}
namespace dbg_1435E0570 {
struct Object_1435E0570;
struct Object_1435E0570_1;
struct Object_1435E0570_1
{
    void* _unk0x00[2];
};
struct Object_1435E0570
{
    char _unk0x00[0x10];
};

static __forceinline void sub_00000001435E0070(void* a0, void* a1, void* a2, void* a3, void* a4) { dbg_1435E0070::sub_00000001435E0070((void*)a0, (unsigned long long)(unsigned long long)a1, (long long)(unsigned long long)a2, (void*)a3, (void*)a4); }
static __forceinline void* sub_00000001435E0480(void* a0) { return (void*)dbg_1435E0480::sub_00000001435E0480((void*)a0); }

static __forceinline void sub_00000001435E0570(Object_1435E0570* pArg1, Object_1435E0570* pArg2, void* pArg3)
{
    long long nLocal1 = pArg2 - pArg1;
    if (nLocal1 < 2)
        return;
    --pArg2;
    Object_1435E0570_1 tLocal2;
    tLocal2 = *(Object_1435E0570_1*)sub_00000001435E0480(pArg2);
    *pArg2 = *(Object_1435E0570*)sub_00000001435E0480(pArg1);
    sub_00000001435E0070(pArg1, nullptr, (void*)(pArg2 - pArg1), sub_00000001435E0480(&tLocal2), pArg3);
}

}
namespace dbg_1435E0880 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_00000001435E0880(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_1435E0F90 {
#define BC_ASSERT(...) ((void)0)
struct Object_1435429D0;
struct Object_1435429D0_1;
struct Object_1435429D0_1
{
    char _unk0x00[0x10];
};
struct Object_1435429D0
{
    void* sub_00000001435E0F90(unsigned int index);
    char _unk0x00[0x8];
    Object_1435429D0_1* p08;                // 0x08
    unsigned int m_size;                    // 0x10
};

__forceinline void* Object_1435429D0::sub_00000001435E0F90(unsigned int index)
{
    BC_ASSERT(index < m_size);
    return &this->p08[(unsigned long long)index];
}
#undef BC_ASSERT
}
namespace dbg_1435E1000 {
#define BC_ASSERT(...) ((void)0)
struct Object_1435429D0;
struct Object_1435429D0_1;
struct Object_1435429D0_1
{
    char _unk0x00[0x10];
};
struct Object_1435429D0
{
    void* sub_00000001435E1000(unsigned int index);
    char _unk0x00[0x8];
    Object_1435429D0_1* p08;                // 0x08
    unsigned int m_size;                    // 0x10
};

__forceinline void* Object_1435429D0::sub_00000001435E1000(unsigned int index)
{
    BC_ASSERT(index < m_size);
    return &this->p08[(unsigned long long)index];
}
#undef BC_ASSERT
}
namespace dbg_1435E2FE0 {
static __forceinline long long sub_00000001435E2FE0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class E8 : unsigned char {};
struct Object_1435E0570;
struct Object_1435E0670;
struct Object_1435E2180;
struct Object_1435E2180_1;
struct Object_1435E2180_2;
struct Object_1435E2180_3;
struct Object_1435E2180_3;
struct Object_1435E2180_5;
struct Object_1435E2180_6;
struct Object_1435E2180_7;
struct Object_1435E2180_8;
struct Object_1435E2180_9;
struct Object_1435E2180_10;
struct Object_1435E2180_11;
struct Object_1435E2180
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
    char _unk0x10[0x8];
    unsigned char n18;                  // 0x18
    char _unk0x19[0x17];
    unsigned char n30;                  // 0x30
    char _unk0x31[0x17];
    unsigned int n48;                   // 0x48
    unsigned char n4C;                  // 0x4C
    unsigned char n4D;                  // 0x4D
    char n4E;                           // 0x4E
    unsigned char n4F;                  // 0x4F
    char _unk0x50[0x4];
    unsigned int n54;                   // 0x54
};
struct Object_1435E2180_1
{
    unsigned char n00;                  // 0x00
};
struct Object_1435E2180_2
{
    long long _unk0x00[2];
};
struct Object_1435E2180_3
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
    int _unk0x0C;
};
struct Object_1435E2180_5
{
    long long _unk0x00[12];
};
struct Object_1435E2180_6
{
    char _unk0x00[0x1C];
    char n1C;                           // 0x1C
    unsigned char n1D;                  // 0x1D
    char _unk0x1E[0x12];
    unsigned int n30;                   // 0x30
    unsigned char n34;                  // 0x34
    char _unk0x35[0x3];
    unsigned int n38;                   // 0x38
    char _unk0x3C[0x14];
    int n50;                            // 0x50
    char _unk0x54[0x4];
    void* p58;                          // 0x58
};
struct Object_1435E2180_7
{
    unsigned char n00;                  // 0x00
};
struct Object_1435E2180_8
{
    unsigned char n00;                  // 0x00
};
struct Object_1435E2180_9
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                            // 0x04
    void* p08;                          // 0x08
};
struct Object_1435E2180_10
{
    int n00;                            // 0x00
};
struct Object_1435E2180_11
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
};

static __forceinline void* sub_00000001403361E0(void* a0, void* a1) { dbg_1403361E0::sub_00000001403361E0((void*)a0, (void*)a1); return (void*)0; }
static __forceinline void* sub_0000000140344000(void* a0, void* a1) { return (void*)dbg_140344000::sub_0000000140344000((unsigned int*)a0, (unsigned int*)a1); }
static __forceinline void sub_000000014041A880(void* a0) { dbg_14041A880::sub_000000014041A880((void*)a0); }
bool sub_0000000140ADDBB0(void*, int);   // 0x0000000140ADDBB0
// iblis: differs the debug build's source gives it this prototype
static __forceinline void sub_00000001435E0570(Object_1435E0570* a0, Object_1435E0570* a1, void* a2) { dbg_1435E0570::sub_00000001435E0570((dbg_1435E0570::Object_1435E0570*)a0, (dbg_1435E0570::Object_1435E0570*)a1, (void*)a2); }
void sub_0000000140ADE460(Object_1435E0670*, Object_1435E0670*, void*);   // 0x0000000140ADE460
// iblis: differs the debug build's source gives it this prototype
static __forceinline void sub_00000001435E0880(void* a0, void* a1) { dbg_1435E0880::sub_00000001435E0880((dbg_1435E0880::D2Record140B65730Strc*)a0, (void*)a1); }
static __forceinline void* sub_00000001435E0F90(void* a0, unsigned int a1) { return (void*)((dbg_1435E0F90::Object_1435429D0*)a0)->sub_00000001435E0F90((unsigned int)a1); }
static __forceinline void* sub_00000001435E1000(void* a0, unsigned int a1) { return (void*)((dbg_1435E1000::Object_1435429D0*)a0)->sub_00000001435E1000((unsigned int)a1); }
static __forceinline void* sub_00000001435E2FE0(void* a0) { return (void*)(unsigned long long)dbg_1435E2FE0::sub_00000001435E2FE0((char*)a0); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

// 0x0000000140ADC4E0
bool sub_0000000140ADC4E0(Object_1435E2180* pArg1, unsigned long long nArg2, unsigned int nArg3)
{
    void* pLocal1;
    sub_00000001435E0880(&pLocal1, pArg1);
    BC_ASSERT_TEXT(nArg3 >= (unsigned int)(pArg1->n4C + (unsigned char)pArg1->n4E + pArg1->n4F), "dstLen >= uint32(m_keySize) + m_offsetSize + m_sizeSize");
    if (false)
    {
        sub_000000014041A880(&nArg3);
    }
    BC_ASSERT_TEXT(pArg1->n54 > 0, "m_totalRemaining > 0");
    sub_00000001435E0570((Object_1435E0570*)sub_00000001435E2FE0(&pArg1->n30), (Object_1435E0570*)(&((Object_1435E2180_1*)((Object_1435E2180_2*)sub_00000001435E2FE0(&pArg1->n30) + pArg1->n48))->n00), pLocal1);
    Object_1435E2180_3 tLocal2;
    tLocal2 = *(Object_1435E2180_3*)sub_00000001435E0F90(&pArg1->n30, pArg1->n48 - 1);
    Object_1435E2180_6* pLocal3 = (Object_1435E2180_6*)((Object_1435E2180_5*)pArg1->p08 + tLocal2.n08);
    unsigned long long nLocal4 = (unsigned long long)tLocal2.p00;
    memcpy((void*)nArg2, (const void*)nLocal4, (unsigned long long)(unsigned int)pArg1->n4C);
    nArg2 += (unsigned long long)(unsigned int)pArg1->n4C;
    nLocal4 += (unsigned long long)(unsigned int)pArg1->n4C;
    unsigned int nLocal5 = pArg1->n4F - pLocal3->n1D;
    memcpy((void*)nArg2, (const void*)nLocal4, (unsigned long long)(unsigned int)pLocal3->n1D);
    if (nLocal5 > 0)
    {
        sub_00000001403361E0((void*)(nArg2 + (unsigned long long)(unsigned int)pLocal3->n1D), (void*)(unsigned long long)nLocal5);
    }
    nArg2 += (unsigned long long)(unsigned int)pArg1->n4F;
    nLocal4 += (unsigned long long)(unsigned int)pLocal3->n1D;
    unsigned long long nLocal6 = 0;
    char nLocal7 = (char)(pLocal3->n1C - 1);
    for (; nLocal7 >= 0; --nLocal7)
    {
        nLocal6 |= (unsigned long long)(unsigned int)((Object_1435E2180_7*)nLocal4)->n00 << (nLocal7 << 3);
        ++nLocal4;
    }
    nLocal6 |= (unsigned long long)tLocal2.n08 << (pArg1->n4D << 3);
    char nLocal8 = (char)(pArg1->n4E - 1);
    for (; nLocal8 >= 0; --nLocal8)
    {
        ((Object_1435E2180_8*)nArg2)->n00 = (unsigned char)(nLocal6 >> (nLocal8 << 3));
        ++nArg2;
    }
    Object_1435E2180_9* pLocal9 = (Object_1435E2180_9*)sub_00000001435E1000(&pArg1->n18, tLocal2.n08);
    --pLocal9->n00;
    --pLocal9->n04;
    if (!pLocal9->n04)
    {
        BC_ASSERT_TEXT(pLocal3->n50 >= 0, "nextIndex.m_currentLoadedIndex >= 0");
        if ((unsigned int)(pLocal3->n50 + 1) < pLocal3->n38)
        {
            BC_ASSERT_TEXT(pLocal9->n00 > 0, "nextIndexState.totalElementsRemaining > 0");
            E8 nLocal10 = (E8)(unsigned char)sub_0000000140ADDBB0(pLocal3, pLocal3->n50 + 1);
            if (nLocal10 != E8())
            {
                return *(bool*)&nLocal10;
            }
            pLocal9->n04 = ((Object_1435E2180_10*)sub_0000000140344000(&pLocal3->n34, &pLocal9->n00))->n00;
            pLocal9->p08 = pLocal3->p58;
            ((Object_1435E2180_11*)sub_00000001435E0F90(&pArg1->n30, pArg1->n48 - 1))->p00 = pLocal9->p08;
            ((Object_1435E2180_11*)sub_00000001435E0F90(&pArg1->n30, pArg1->n48 - 1))->n08 = tLocal2.n08;
            sub_0000000140ADE460((Object_1435E0670*)sub_00000001435E2FE0(&pArg1->n30), (Object_1435E0670*)(&((Object_1435E2180_1*)((Object_1435E2180_2*)sub_00000001435E2FE0(&pArg1->n30) + pArg1->n48))->n00), pLocal1);
        }
        else
        {
            BC_ASSERT_TEXT(!pLocal9->n00, "nextIndexState.totalElementsRemaining == 0");
            --pArg1->n48;
        }
    }
    else
    {
        BC_ASSERT_TEXT(pLocal9->n00 > 0, "nextIndexState.totalElementsRemaining > 0");
        pLocal9->p08 = (char*)pLocal9->p08 + pLocal3->n30;
        ((Object_1435E2180_11*)sub_00000001435E0F90(&pArg1->n30, pArg1->n48 - 1))->p00 = pLocal9->p08;
        ((Object_1435E2180_11*)sub_00000001435E0F90(&pArg1->n30, pArg1->n48 - 1))->n08 = tLocal2.n08;
        sub_0000000140ADE460((Object_1435E0670*)sub_00000001435E2FE0(&pArg1->n30), (Object_1435E0670*)(&((Object_1435E2180_1*)((Object_1435E2180_2*)sub_00000001435E2FE0(&pArg1->n30) + pArg1->n48))->n00), pLocal1);
    }
    --pArg1->n54;
    BC_ASSERT_TEXT((pArg1->n54 > 0 || !pArg1->n48), "m_totalRemaining > 0 || m_heapSize == 0");
    return false;
}
