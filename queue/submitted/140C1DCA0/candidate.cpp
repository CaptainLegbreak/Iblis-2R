// The Debug build's source for this function (Iblis-2R-Debug 0x143E87920) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
struct D2AssertSite;
namespace dbg_140335480 {
struct Object_140335480;
struct Object_140335480
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
};

static __forceinline void* sub_0000000140335480(Object_140335480* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = pArg3;
    pArg1->p10 = 0;
    pArg1->p18 = pArg4;
    if (pArg1->p08 > (void*)0)
    {
        ((unsigned char*)pArg1->p00)[0] = 0;
    }
    return pArg1;
}

}
namespace dbg_143776A30 {
struct Object_143776A30;
struct Object_143776A30
{
    unsigned char n00;                  // 0x00
};

extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long strlen(const char*);

static __forceinline void* bcStrCopy(void* pArg1, unsigned long long nArg2, void* pArg3)
{
    void* pLocal1 = (void*)strlen((const char*)pArg3);
    if (nArg2 > 0)
    {
        --nArg2;
        unsigned long long nLocal2 = pLocal1 < (void*)nArg2 ? (unsigned long long)pLocal1 : nArg2;
        memcpy(pArg1, pArg3, nLocal2);
        ((Object_143776A30*)((char*)pArg1 + nLocal2))->n00 = 0;
    }
    return pLocal1;
}

}
namespace dbg_143776B80 {
static __forceinline void* sub_0000000143776A30(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }

static __forceinline void* sub_0000000143776B80(void* pArg1, void* pArg2, void* pArg3)
{
    void* pLocal1 = (void*)strlen((const char*)pArg1);
    pArg2 = pArg2 > pLocal1 ? (void*)((long long)pArg2 - (long long)pLocal1) : nullptr;
    return (void*)((long long)pLocal1 + (long long)sub_0000000143776A30((void*)((long long)pArg1 + (long long)pLocal1), pArg2, pArg3));
}

}
namespace dbg_143777530 {
static __forceinline void* bcStrCopy(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }
static __forceinline void* bcStrCat(void* a0, void* a1, void* a2) { return (void*)dbg_143776B80::sub_0000000143776B80((void*)a0, (void*)a1, (void*)a2); }

static __forceinline void* sub_0000000143777530(void* dst, void* dstLen, void* value)
{
    if (!value)
        return bcStrCopy(dst, dstLen, (void*)"nullptr");
    bcStrCopy(dst, dstLen, (void*)"\"");
    bcStrCat(dst, dstLen, value);
    return bcStrCat(dst, dstLen, (void*)"\"");
}

}
namespace dbg_14377EC80 {
struct Object_14377EC80;
struct Object_14377EC80
{
    long long n00;                          // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
};

static __forceinline void* bcStrCopy(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }

namespace bcDebugArgs { void Append(Object_14377EC80* pArg1, void* str); }

static __forceinline void bcDebugArgs::Append(Object_14377EC80* pArg1, void* str)
{
    if (pArg1->n10 < pArg1->n08)
    {
        long long nLocal1 = (long long)bcStrCopy((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), str);
        unsigned long long nLocal2 = pArg1->n10;
        pArg1->n10 = nLocal2 + nLocal1;
        if (pArg1->n10 >= pArg1->n08)
            pArg1->n10 = pArg1->n08 - 1;
    }
}

}
namespace dbg_143777CD0 {
struct Object_14377EC80;
struct Object_143777CD0;
struct Object_143777CD0
{
    void* m_dst;                            // 0x00
    char _unk0x08[0x10];
    void* m_names;                          // 0x18
};

namespace bcDebugArgs {
static __forceinline void Append(Object_14377EC80* a0, void* a1) { dbg_14377EC80::bcDebugArgs::Append((dbg_14377EC80::Object_14377EC80*)a0, (void*)a1); }
}
extern "C" unsigned long long strlen(const char*);

static __forceinline void sub_0000000143777CD0(Object_143777CD0* pArg1)
{
    if ((char)((unsigned char*)pArg1->m_dst)[0])
    {
        bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"\n");
    }
    if (pArg1->m_names)
    {
        unsigned long long name = (unsigned long long)pArg1->m_names;
        if (!(char)((unsigned char*)((void*)name))[0])
        {
            ++name;
            if (!(char)((unsigned char*)((void*)name))[0])
            {
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"... = ");
            }
            else
            {
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"[");
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)name);
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"] = ...\n... = ");
            }
        }
        else
        {
            if ((char)((unsigned char*)((void*)name))[0] != 34)
            {
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)name);
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)" = ");
            }
        }
        if ((char)((unsigned char*)((void*)name))[0])
        {
            pArg1->m_names = (char*)(void*)name + strlen((const char*)name) + 1;
        }
    }
}

}
namespace dbg_143777E20 {
struct Object_143777E20;
struct Object_143777E20
{
    void* p00;                          // 0x00
    char _unk0x08[0x8];
    unsigned long long n10;             // 0x10
};

extern "C" unsigned long long strlen(const char*);

static __forceinline void sub_0000000143777E20(Object_143777E20* pArg1)
{
    unsigned long long nLocal1 = strlen((const char*)((char*)pArg1->p00 + pArg1->n10));
    void* pLocal2 = (void*)pArg1->n10;
    pArg1->n10 = (unsigned long long)((char*)pLocal2 + nLocal1);
}

}
namespace dbg_140516500 {
struct Object_14034D690;
struct Object_14034D690
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
    long long n10;                          // 0x10
};

static __forceinline void* sub_0000000143777530(void* a0, void* a1, void* a2) { return (void*)dbg_143777530::sub_0000000143777530((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void sub_0000000143777CD0(void* a0) { dbg_143777CD0::sub_0000000143777CD0((dbg_143777CD0::Object_143777CD0*)a0); }
static __forceinline void sub_0000000143777E20(void* a0) { dbg_143777E20::sub_0000000143777E20((dbg_143777E20::Object_143777E20*)a0); }

static __forceinline void sub_0000000140516500(Object_14034D690* pArg1, void* pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777530((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), pArg2);
    sub_0000000143777E20(pArg1);
}

}
namespace dbg_1436FF570 {
static __forceinline void* sub_00000001436FF570(char cArg1)
{
    return (void*)(long long)(!(cArg1 & 0x80) ? 1 : (cArg1 & 0xE0) == 192 && (unsigned char)cArg1 >= 194 ? 2 : (cArg1 & 0xF0) == 224 ? 3 : (cArg1 & 0xF8) == 240 && (unsigned char)cArg1 < 245 ? 4 : 0);
}

}
namespace dbg_14377FE40 {
static __forceinline bool sub_000000014377FE40(char cArg1)
{
    return (cArg1 & 0xC0) == 128;
}

}
namespace dbg_143778B00 {
static __forceinline void* sub_00000001436FF570(char a0) { return (void*)dbg_1436FF570::sub_00000001436FF570(a0); }
static __forceinline bool sub_000000014377FE40(char a0) { return dbg_14377FE40::sub_000000014377FE40(a0); }

static __forceinline void* _bcUtf8TrailingPartialSequenceLen(unsigned char* dst, unsigned char* dstEnd)
{
    unsigned char* truncateEnd = dstEnd;
    while (truncateEnd > dst && sub_000000014377FE40(truncateEnd[-1]))
    {
        --truncateEnd;
    }
    if (truncateEnd > dst)
    {
        long long sequenceLength = (long long)sub_00000001436FF570(truncateEnd[-1]);
        if ((unsigned long long)sequenceLength > 1)
        {
            --truncateEnd;
            if ((unsigned long long)((long long)truncateEnd + sequenceLength) > (unsigned long long)dstEnd)
                return (void*)((long long)dstEnd - (long long)truncateEnd);
        }
    }
    return nullptr;
}

}
namespace dbg_143777E80 {
struct Object_143777E80;
struct Object_143777E80_1;
struct Object_143777E80_1
{
    char _unk0x00[0x3];
};
struct Object_143777E80
{
    long long n00;                          // 0x00
    unsigned long long n08;                 // 0x08
    Object_143777E80_1* p10;                // 0x10
};

static __forceinline void* bcStrCopy(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }
static __forceinline void* _bcUtf8TrailingPartialSequenceLen(unsigned char* a0, unsigned char* a1) { return (void*)dbg_143778B00::_bcUtf8TrailingPartialSequenceLen((unsigned char*)a0, (unsigned char*)a1); }

namespace bcDebugArgs { void Truncate(Object_143777E80* pArg1); }

static __forceinline void bcDebugArgs::Truncate(Object_143777E80* pArg1)
{
    if (pArg1->n08 > 3 && (unsigned long long)pArg1->p10 == pArg1->n08 - 1)
    {
        --pArg1->p10;
        long long nLocal1 = (long long)_bcUtf8TrailingPartialSequenceLen((unsigned char*)pArg1->n00, (unsigned char*)(pArg1->n00 + (long long)pArg1->p10));
        Object_143777E80_1* pLocal2 = pArg1->p10;
        pArg1->p10 = (Object_143777E80_1*)((long long)pLocal2 - nLocal1);
        bcStrCopy((void*)(pArg1->n00 + (long long)pArg1->p10), (void*)(pArg1->n08 - (long long)pArg1->p10), (void*)"...");
        ++pArg1->p10;
    }
}

}
namespace dbg_1405162A0 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_0000000140516500(void* a0, void* a1) { dbg_140516500::sub_0000000140516500((dbg_140516500::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_00000001405162A0(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_0000000140516500(pArg1, pArg2);
        bcDebugArgs::Truncate((Object_143777E80*)pArg1);
    }
    return pArg1->p00;
}

}
namespace dbg_141A0DEF0 {
static __forceinline void bcAtomicThreadFence(int m)
{
    if (!m)
    {
        return;
    }
    if (m != 5)
    {
        return;
    }
    _mm_mfence();
}

}
namespace dbg_143780BC0 {
extern void* g_0000000149AEE740;
static __forceinline void bcAtomicThreadFence(int a0) { dbg_141A0DEF0::bcAtomicThreadFence(a0); }

static __forceinline bool _bcCallHandleError(void* record, void* detail)
{
    void* handler = g_0000000149AEE740;
    bcAtomicThreadFence(2);
    void* pLocal2 = handler;
    return ((bool (*)(void*, void*))pLocal2)(record, detail);
}

}
namespace dbg_140516310 {
struct D2AssertArgsStrc;
struct D2DetailedAssertSite;
struct Object_140366150;
struct Object_140366150_1;
struct Object_140366150_1
{
    char _unk0x00[0x20];
};
struct Object_140366150
{
    char _unk0x00[0x1000];
};
struct D2DetailedAssertSite
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};

static __forceinline void* sub_0000000140335480(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_140335480::sub_0000000140335480((dbg_140335480::Object_140335480*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_00000001405162A0(void* a0, void* a1) { return (void*)dbg_1405162A0::sub_00000001405162A0((dbg_1405162A0::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_00000001405162A0(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_142A481A0 {
#define BC_ASSERT(...) ((void)0)
struct Object_142A481A0;
struct Object_142A481A0
{
    void* sub_0000000142A481A0();
    char _unk0x00[0x8];
    unsigned char m_isString;               // 0x08
    char _unk0x09[0x7];
    unsigned char n10;                      // 0x10
};

__forceinline void* Object_142A481A0::sub_0000000142A481A0()
{
    BC_ASSERT(m_isString);
    return &this->n10;
}
#undef BC_ASSERT
}
namespace dbg_143776500 {
struct Object_143776500;
struct Object_143776500
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_0000000143776500(unsigned long long nArg1, char nArg2)
{
    for (;;)
    {
        char nLocal1 = (char)((Object_143776500*)nArg1)->n00;
        if (nLocal1 == nArg2)
        {
            return (void*)nArg1;
        }
        else
        {
            if (!nLocal1)
            {
                return 0;
            }
        }
        ++nArg1;
    }
}

}
namespace dbg_143C38700 {
struct Object_143BFFA50;
struct Object_143BFFA50
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38700(Object_143BFFA50* pArg1)
{
    pArg1->an10[0] |= 0x8000;
}

}
namespace dbg_143C38440 {
struct Object_143C2DE10;
struct Object_143C2DE10
{
    char _unk0x00[0x4C];
    int n4C;                                // 0x4C
};

static __forceinline void sub_0000000143C38700(void* a0) { dbg_143C38700::sub_0000000143C38700((dbg_143C38700::Object_143BFFA50*)a0); }

static __forceinline void sub_0000000143C38440(Object_143C2DE10* pArg1, int nArg2)
{
    sub_0000000143C38700(pArg1);
    pArg1->n4C = nArg2;
}

}
namespace dbg_143C38740 {
struct Object_143BFFDD0;
struct Object_143BFFDD0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38740(Object_143BFFDD0* pArg1)
{
    pArg1->an10[0] |= 0x200000;
}

}
namespace dbg_143C38480 {
struct Object_143C2DF90;
struct Object_143C2DF90
{
    char _unk0x00[0x64];
    int n64;                                // 0x64
};

static __forceinline void sub_0000000143C38740(void* a0) { dbg_143C38740::sub_0000000143C38740((dbg_143C38740::Object_143BFFDD0*)a0); }

static __forceinline void sub_0000000143C38480(Object_143C2DF90* pArg1, int nArg2)
{
    sub_0000000143C38740(pArg1);
    pArg1->n64 = nArg2;
}

}
namespace dbg_143C38780 {
struct Object_143BFFCD0;
struct Object_143BFFCD0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38780(Object_143BFFCD0* pArg1)
{
    pArg1->an10[0] |= 0x40000;
}

}
namespace dbg_143C384C0 {
struct Object_143C2DD90;
struct Object_143C2DD90
{
    char _unk0x00[0x58];
    int n58;                                // 0x58
};

static __forceinline void sub_0000000143C38780(void* a0) { dbg_143C38780::sub_0000000143C38780((dbg_143C38780::Object_143BFFCD0*)a0); }

static __forceinline void sub_0000000143C384C0(Object_143C2DD90* pArg1, int nArg2)
{
    sub_0000000143C38780(pArg1);
    pArg1->n58 = nArg2;
}

}
namespace dbg_143C387C0 {
struct Object_143BFFB10;
struct Object_143BFFB10
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C387C0(Object_143BFFB10* pArg1)
{
    pArg1->an10[0] |= 0x10000;
}

}
namespace dbg_143C38500 {
struct Object_143C191D0;
struct Object_143C191D0
{
    char _unk0x00[0x50];
    int n50;                                // 0x50
};

static __forceinline void sub_0000000143C387C0(void* a0) { dbg_143C387C0::sub_0000000143C387C0((dbg_143C387C0::Object_143BFFB10*)a0); }

static __forceinline void sub_0000000143C38500(Object_143C191D0* pArg1, int value)
{
    sub_0000000143C387C0(pArg1);
    pArg1->n50 = value;
}

}
namespace dbg_143C38800 {
struct Object_143BCF760;
struct Object_143BCF760
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38800(Object_143BCF760* pArg1)
{
    pArg1->an10[0] |= 512;
}

}
namespace dbg_143C38540 {
struct Object_143BFF7D0;
struct Object_143BFF7D0
{
    char _unk0x00[0x34];
    int n34;                                // 0x34
};

static __forceinline void sub_0000000143C38800(void* a0) { dbg_143C38800::sub_0000000143C38800((dbg_143C38800::Object_143BCF760*)a0); }

static __forceinline void sub_0000000143C38540(Object_143BFF7D0* pArg1, int nArg2)
{
    sub_0000000143C38800(pArg1);
    pArg1->n34 = nArg2;
}

}
namespace dbg_143C38840 {
struct Object_143BFFC10;
struct Object_143BFFC10
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38840(Object_143BFFC10* pArg1)
{
    pArg1->an10[0] |= 0x800000;
}

}
namespace dbg_143C38580 {
struct Object_143C38580;
struct Object_143C38580
{
    char _unk0x00[0x3F];
    unsigned char n3F;                      // 0x3F
};

static __forceinline void sub_0000000143C38840(void* a0) { dbg_143C38840::sub_0000000143C38840((dbg_143C38840::Object_143BFFC10*)a0); }

static __forceinline void sub_0000000143C38580(Object_143C38580* pArg1, unsigned char nArg2)
{
    sub_0000000143C38840(pArg1);
    pArg1->n3F = nArg2;
}

}
namespace dbg_143C38880 {
struct Object_143BFFD50;
struct Object_143BFFD50
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38880(Object_143BFFD50* pArg1)
{
    pArg1->an10[0] |= 0x20000;
}

}
namespace dbg_143C385C0 {
struct Object_143C192C0;
struct Object_143C192C0
{
    char _unk0x00[0x54];
    int n54;                                // 0x54
};

static __forceinline void sub_0000000143C38880(void* a0) { dbg_143C38880::sub_0000000143C38880((dbg_143C38880::Object_143BFFD50*)a0); }

static __forceinline void sub_0000000143C385C0(Object_143C192C0* pArg1, int nArg2)
{
    sub_0000000143C38880(pArg1);
    pArg1->n54 = nArg2;
}

}
namespace dbg_143C388C0 {
struct Object_143BFF9D0;
struct Object_143BFF9D0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C388C0(Object_143BFF9D0* pArg1)
{
    pArg1->an10[0] |= 0x1000000;
}

}
namespace dbg_143C38600 {
struct Object_143C38600;
struct Object_143C38600
{
    char _unk0x00[0x6C];
    int n6C;                                // 0x6C
};

static __forceinline void sub_0000000143C388C0(void* a0) { dbg_143C388C0::sub_0000000143C388C0((dbg_143C388C0::Object_143BFF9D0*)a0); }

static __forceinline void sub_0000000143C38600(Object_143C38600* pArg1, int nArg2)
{
    sub_0000000143C388C0(pArg1);
    pArg1->n6C = nArg2;
}

}
namespace dbg_143C38900 {
struct Object_143BCF8A0;
struct Object_143BCF8A0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38900(Object_143BCF8A0* pArg1)
{
    pArg1->an10[0] |= 0x800;
}

}
namespace dbg_143C38640 {
struct Object_143C2E0D0;
struct Object_143C2E0D0
{
    char _unk0x00[0x38];
    int n38;                                // 0x38
};

static __forceinline void sub_0000000143C38900(void* a0) { dbg_143C38900::sub_0000000143C38900((dbg_143C38900::Object_143BCF8A0*)a0); }

static __forceinline void sub_0000000143C38640(Object_143C2E0D0* pArg1, int nArg2)
{
    sub_0000000143C38900(pArg1);
    pArg1->n38 = nArg2;
}

}
namespace dbg_143C38940 {
struct Object_1404B7CE0;
struct Object_1404B7CE0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38940(Object_1404B7CE0* pArg1)
{
    pArg1->an10[0] |= 8;
}

}
namespace dbg_143C38680 {
struct Object_14057B250;
struct Object_14057B250
{
    char _unk0x00[0x24];
    int n24;                                // 0x24
};

static __forceinline void sub_0000000143C38940(void* a0) { dbg_143C38940::sub_0000000143C38940((dbg_143C38940::Object_1404B7CE0*)a0); }

static __forceinline void sub_0000000143C38680(Object_14057B250* pArg1, int nArg2)
{
    sub_0000000143C38940(pArg1);
    pArg1->n24 = nArg2;
}

}
namespace dbg_143C38980 {
struct Object_140365150;
struct Object_140365150
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38980(Object_140365150* pArg1)
{
    pArg1->an10[0] |= 4;
}

}
namespace dbg_143C386C0 {
struct Object_14057B210;
struct Object_14057B210
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
};

static __forceinline void sub_0000000143C38980(void* a0) { dbg_143C38980::sub_0000000143C38980((dbg_143C38980::Object_140365150*)a0); }

static __forceinline void sub_0000000143C386C0(Object_14057B210* pArg1, int nArg2)
{
    sub_0000000143C38980(pArg1);
    pArg1->n20 = nArg2;
}

}
namespace dbg_143C389C0 {
struct Object_143BCF720;
struct Object_143BCF720
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C389C0(Object_143BCF720* pArg1)
{
    pArg1->an10[0] |= 256;
}

}
namespace dbg_143C38E00 {
struct Object_14050A330;
struct Object_14050A330
{
    char _unk0x00[0x30];
    int n30;                                // 0x30
};

static __forceinline void sub_0000000143C389C0(void* a0) { dbg_143C389C0::sub_0000000143C389C0((dbg_143C389C0::Object_143BCF720*)a0); }

static __forceinline void sub_0000000143C38E00(Object_14050A330* pArg1, int nArg2)
{
    sub_0000000143C389C0(pArg1);
    pArg1->n30 = nArg2;
}

}
namespace dbg_143C38A00 {
struct Object_143BFFA10;
struct Object_143BFFA10
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38A00(Object_143BFFA10* pArg1)
{
    pArg1->an10[0] |= 0x400000;
}

}
namespace dbg_143C38E40 {
struct Object_143BFF570;
struct Object_143BFF570
{
    char _unk0x00[0x68];
    int n68;                                // 0x68
};

static __forceinline void sub_0000000143C38A00(void* a0) { dbg_143C38A00::sub_0000000143C38A00((dbg_143C38A00::Object_143BFFA10*)a0); }

static __forceinline void sub_0000000143C38E40(Object_143BFF570* pArg1, int nArg2)
{
    sub_0000000143C38A00(pArg1);
    pArg1->n68 = nArg2;
}

}
namespace dbg_143C38A40 {
struct Object_143C38A40;
struct Object_143C38A40
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38A40(Object_143C38A40* pArg1)
{
    pArg1->an10[0] |= 0x8000000;
}

}
namespace dbg_143C38E80 {
struct Object_143BFFE90;
struct Object_143BFFE90
{
    char _unk0x00[0x78];
    int n78;                                // 0x78
};

static __forceinline void sub_0000000143C38A40(void* a0) { dbg_143C38A40::sub_0000000143C38A40((dbg_143C38A40::Object_143C38A40*)a0); }

static __forceinline void sub_0000000143C38E80(Object_143BFFE90* pArg1, int nArg2)
{
    sub_0000000143C38A40(pArg1);
    pArg1->n78 = nArg2;
}

}
namespace dbg_143C38A80 {
struct Object_143BFF890;
struct Object_143BFF890
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38A80(Object_143BFF890* pArg1)
{
    pArg1->an10[0] |= 0x4000000;
}

}
namespace dbg_143C38EC0 {
struct Object_143C38EC0;
struct Object_143C38EC0
{
    char _unk0x00[0x74];
    int n74;                                // 0x74
};

static __forceinline void sub_0000000143C38A80(void* a0) { dbg_143C38A80::sub_0000000143C38A80((dbg_143C38A80::Object_143BFF890*)a0); }

static __forceinline void sub_0000000143C38EC0(Object_143C38EC0* pArg1, int nArg2)
{
    sub_0000000143C38A80(pArg1);
    pArg1->n74 = nArg2;
}

}
namespace dbg_143C38AC0 {
struct Object_14039A020;
struct Object_14039A020
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38AC0(Object_14039A020* pArg1)
{
    pArg1->an10[0] |= 32;
}

}
namespace dbg_143C38F00 {
struct Object_143C38F00;
struct Object_143C38F00
{
    char _unk0x00[0x3C];
    unsigned char n3C;                      // 0x3C
};

static __forceinline void sub_0000000143C38AC0(void* a0) { dbg_143C38AC0::sub_0000000143C38AC0((dbg_143C38AC0::Object_14039A020*)a0); }

static __forceinline void sub_0000000143C38F00(Object_143C38F00* pArg1, unsigned char nArg2)
{
    sub_0000000143C38AC0(pArg1);
    pArg1->n3C = nArg2;
}

}
namespace dbg_143C38B00 {
struct Object_143BCF5A0;
struct Object_143BCF5A0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38B00(Object_143BCF5A0* pArg1)
{
    pArg1->an10[0] |= 64;
}

}
namespace dbg_143C38F40 {
struct Object_143C38F40;
struct Object_143C38F40
{
    char _unk0x00[0x3D];
    unsigned char n3D;                      // 0x3D
};

static __forceinline void sub_0000000143C38B00(void* a0) { dbg_143C38B00::sub_0000000143C38B00((dbg_143C38B00::Object_143BCF5A0*)a0); }

static __forceinline void sub_0000000143C38F40(Object_143C38F40* pArg1, unsigned char nArg2)
{
    sub_0000000143C38B00(pArg1);
    pArg1->n3D = nArg2;
}

}
namespace dbg_143C38B40 {
struct Object_1404CDEE0;
struct Object_1404CDEE0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38B40(Object_1404CDEE0* pArg1)
{
    pArg1->an10[0] |= 16;
}

}
namespace dbg_143C38F80 {
struct Object_1404E5F40;
struct Object_1404E5F40
{
    char _unk0x00[0x28];
    int n28;                                // 0x28
};

static __forceinline void sub_0000000143C38B40(void* a0) { dbg_143C38B40::sub_0000000143C38B40((dbg_143C38B40::Object_1404CDEE0*)a0); }

static __forceinline void sub_0000000143C38F80(Object_1404E5F40* pArg1, int nArg2)
{
    sub_0000000143C38B40(pArg1);
    pArg1->n28 = nArg2;
}

}
namespace dbg_143C38B80 {
struct Object_140365190;
struct Object_140365190
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38B80(Object_140365190* pArg1)
{
    pArg1->an10[0] |= 2;
}

}
namespace dbg_143C38FC0 {
struct Object_14057B290;
struct Object_14057B290
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
};

static __forceinline void sub_0000000143C38B80(void* a0) { dbg_143C38B80::sub_0000000143C38B80((dbg_143C38B80::Object_140365190*)a0); }

static __forceinline void sub_0000000143C38FC0(Object_14057B290* pArg1, int nArg2)
{
    sub_0000000143C38B80(pArg1);
    pArg1->n1C = nArg2;
}

}
namespace dbg_143C38BC0 {
struct Object_1403651D0;
struct Object_1403651D0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38BC0(Object_1403651D0* pArg1)
{
    pArg1->an10[0] |= 1;
}

}
namespace dbg_143C39000 {
struct Object_14057B1D0;
struct Object_14057B1D0
{
    char _unk0x00[0x18];
    int n18;                                // 0x18
};

static __forceinline void sub_0000000143C38BC0(void* a0) { dbg_143C38BC0::sub_0000000143C38BC0((dbg_143C38BC0::Object_1403651D0*)a0); }

static __forceinline void sub_0000000143C39000(Object_14057B1D0* pArg1, int nArg2)
{
    sub_0000000143C38BC0(pArg1);
    pArg1->n18 = nArg2;
}

}
namespace dbg_143C38C00 {
struct Object_143BCF5E0;
struct Object_143BCF5E0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38C00(Object_143BCF5E0* pArg1)
{
    pArg1->an10[0] |= 128;
}

}
namespace dbg_143C39040 {
struct Object_1404E5F00;
struct Object_1404E5F00
{
    char _unk0x00[0x2C];
    int n2C;                                // 0x2C
};

static __forceinline void sub_0000000143C38C00(void* a0) { dbg_143C38C00::sub_0000000143C38C00((dbg_143C38C00::Object_143BCF5E0*)a0); }

static __forceinline void sub_0000000143C39040(Object_1404E5F00* pArg1, int nArg2)
{
    sub_0000000143C38C00(pArg1);
    pArg1->n2C = nArg2;
}

}
namespace dbg_143C38C40 {
struct Object_143BFFB50;
struct Object_143BFFB50
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38C40(Object_143BFFB50* pArg1)
{
    pArg1->an10[0] |= 0x100000;
}

}
namespace dbg_143C39080 {
struct Object_143C2DF10;
struct Object_143C2DF10
{
    char _unk0x00[0x60];
    int n60;                                // 0x60
};

static __forceinline void sub_0000000143C38C40(void* a0) { dbg_143C38C40::sub_0000000143C38C40((dbg_143C38C40::Object_143BFFB50*)a0); }

static __forceinline void sub_0000000143C39080(Object_143C2DF10* pArg1, int nArg2)
{
    sub_0000000143C38C40(pArg1);
    pArg1->n60 = nArg2;
}

}
namespace dbg_143C38C80 {
struct Object_143BFF850;
struct Object_143BFF850
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38C80(Object_143BFF850* pArg1)
{
    pArg1->an10[0] |= 0x2000000;
}

}
namespace dbg_143C390C0 {
struct Object_143BFFE50;
struct Object_143BFFE50
{
    char _unk0x00[0x70];
    int n70;                                // 0x70
};

static __forceinline void sub_0000000143C38C80(void* a0) { dbg_143C38C80::sub_0000000143C38C80((dbg_143C38C80::Object_143BFF850*)a0); }

static __forceinline void sub_0000000143C390C0(Object_143BFFE50* pArg1, int nArg2)
{
    sub_0000000143C38C80(pArg1);
    pArg1->n70 = nArg2;
}

}
namespace dbg_143C38CC0 {
struct Object_143BD5590;
struct Object_143BD5590
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38CC0(Object_143BD5590* pArg1)
{
    pArg1->an10[0] |= 0x4000;
}

}
namespace dbg_143C39100 {
struct Object_143C2DE50;
struct Object_143C2DE50
{
    char _unk0x00[0x48];
    int n48;                                // 0x48
};

static __forceinline void sub_0000000143C38CC0(void* a0) { dbg_143C38CC0::sub_0000000143C38CC0((dbg_143C38CC0::Object_143BD5590*)a0); }

static __forceinline void sub_0000000143C39100(Object_143C2DE50* pArg1, int nArg2)
{
    sub_0000000143C38CC0(pArg1);
    pArg1->n48 = nArg2;
}

}
namespace dbg_143C38D00 {
struct Object_143BD5550;
struct Object_143BD5550
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38D00(Object_143BD5550* pArg1)
{
    pArg1->an10[0] |= 0x2000;
}

}
namespace dbg_143C39140 {
struct Object_143BFFFD0;
struct Object_143BFFFD0
{
    char _unk0x00[0x44];
    int n44;                                // 0x44
};

static __forceinline void sub_0000000143C38D00(void* a0) { dbg_143C38D00::sub_0000000143C38D00((dbg_143C38D00::Object_143BD5550*)a0); }

static __forceinline void sub_0000000143C39140(Object_143BFFFD0* pArg1, int nArg2)
{
    sub_0000000143C38D00(pArg1);
    pArg1->n44 = nArg2;
}

}
namespace dbg_143C38D40 {
struct Object_143BFFD10;
struct Object_143BFFD10
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38D40(Object_143BFFD10* pArg1)
{
    pArg1->an10[0] |= 0x80000;
}

}
namespace dbg_143C39180 {
struct Object_143C2DF50;
struct Object_143C2DF50
{
    char _unk0x00[0x5C];
    int n5C;                                // 0x5C
};

static __forceinline void sub_0000000143C38D40(void* a0) { dbg_143C38D40::sub_0000000143C38D40((dbg_143C38D40::Object_143BFFD10*)a0); }

static __forceinline void sub_0000000143C39180(Object_143C2DF50* pArg1, int nArg2)
{
    sub_0000000143C38D40(pArg1);
    pArg1->n5C = nArg2;
}

}
namespace dbg_143C38D80 {
struct Object_143BCF7E0;
struct Object_143BCF7E0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38D80(Object_143BCF7E0* pArg1)
{
    pArg1->an10[0] |= 0x400;
}

}
namespace dbg_143C391C0 {
struct Object_143C391C0;
struct Object_143C391C0
{
    char _unk0x00[0x3E];
    unsigned char n3E;                      // 0x3E
};

static __forceinline void sub_0000000143C38D80(void* a0) { dbg_143C38D80::sub_0000000143C38D80((dbg_143C38D80::Object_143BCF7E0*)a0); }

static __forceinline void sub_0000000143C391C0(Object_143C391C0* pArg1, unsigned char nArg2)
{
    sub_0000000143C38D80(pArg1);
    pArg1->n3E = nArg2;
}

}
namespace dbg_143C38DC0 {
struct Object_143BCF8E0;
struct Object_143BCF8E0
{
    char _unk0x00[0x10];
    int an10[1];                            // 0x10
};

static __forceinline void sub_0000000143C38DC0(Object_143BCF8E0* pArg1)
{
    pArg1->an10[0] |= 0x1000;
}

}
namespace dbg_143C39200 {
struct Object_143BFFF90;
struct Object_143BFFF90
{
    char _unk0x00[0x40];
    int n40;                                // 0x40
};

static __forceinline void sub_0000000143C38DC0(void* a0) { dbg_143C38DC0::sub_0000000143C38DC0((dbg_143C38DC0::Object_143BCF8E0*)a0); }

static __forceinline void sub_0000000143C39200(Object_143BFFF90* pArg1, int nArg2)
{
    sub_0000000143C38DC0(pArg1);
    pArg1->n40 = nArg2;
}

}
namespace dbg_1408EC2C0 {
static __forceinline void* sub_00000001408EC2C0(long long nArg1, long long nArg2)
{
    memset((void*)nArg1, 0, nArg2);
    return (void*)(nArg1 + nArg2);
}

}
namespace dbg_143E8BD40 {
static __forceinline void* sub_00000001408EC2C0(void* a0, void* a1) { return (void*)dbg_1408EC2C0::sub_00000001408EC2C0((long long)(unsigned long long)a0, (long long)(unsigned long long)a1); }

static __forceinline void* sub_0000000143E8BD40(void* pArg1)
{
    return sub_00000001408EC2C0(pArg1, (void*)32);
}

}
#define BC_ASSERT_MESSAGE(expr, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_0000000140516310(D2AssertSite*, const char*, ...);

struct Object_143C38580;
struct Object_143C38600;
struct Object_143C38EC0;
struct Object_143C38F00;
struct Object_143C38F40;
struct Object_143C391C0;
struct Object_143E87920;
struct Object_143E87920_1;
struct SettingGroup;
struct Setting_0000000140093760;
struct Object_143E87920_1
{
    char _unk0x00[0x20];
};
struct Object_143E87920
{
    unsigned char an00[1];                  // 0x00
    unsigned char an01[1];                  // 0x01
};

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140093620();   // 0x0000000140093620
static __forceinline SettingGroup* Call_sub_0000000140093620() { return (SettingGroup*)sub_0000000140093620(); }
Setting_0000000140093760* sub_0000000140093760();   // 0x0000000140093760
Setting_0000000140093760* sub_0000000140093890();   // 0x0000000140093890
Setting_0000000140093760* sub_00000001400939C0();   // 0x00000001400939C0
Setting_0000000140093760* sub_0000000140093AF0();   // 0x0000000140093AF0
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140093C20();   // 0x0000000140093C20
static __forceinline void* Call_sub_0000000140093C20() { return (void*)sub_0000000140093C20(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140093DA0();   // 0x0000000140093DA0
static __forceinline void* Call_sub_0000000140093DA0() { return (void*)sub_0000000140093DA0(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094090();   // 0x0000000140094090
static __forceinline void* Call_sub_0000000140094090() { return (void*)sub_0000000140094090(); }
struct GameResolutionSetting_1400941B0;
GameResolutionSetting_1400941B0* sub_00000001400941B0();   // 0x00000001400941B0
static __forceinline void* Call_sub_00000001400941B0() { return (void*)sub_00000001400941B0(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094440();   // 0x0000000140094440
static __forceinline void* Call_sub_0000000140094440() { return (void*)sub_0000000140094440(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094560();   // 0x0000000140094560
static __forceinline void* Call_sub_0000000140094560() { return (void*)sub_0000000140094560(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094610();   // 0x0000000140094610
static __forceinline void* Call_sub_0000000140094610() { return (void*)sub_0000000140094610(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094720();   // 0x0000000140094720
static __forceinline void* Call_sub_0000000140094720() { return (void*)sub_0000000140094720(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094840();   // 0x0000000140094840
static __forceinline void* Call_sub_0000000140094840() { return (void*)sub_0000000140094840(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094CE0();   // 0x0000000140094CE0
static __forceinline void* Call_sub_0000000140094CE0() { return (void*)sub_0000000140094CE0(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094F40();   // 0x0000000140094F40
static __forceinline void* Call_sub_0000000140094F40() { return (void*)sub_0000000140094F40(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095100();   // 0x0000000140095100
static __forceinline void* Call_sub_0000000140095100() { return (void*)sub_0000000140095100(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095220();   // 0x0000000140095220
static __forceinline void* Call_sub_0000000140095220() { return (void*)sub_0000000140095220(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095340();   // 0x0000000140095340
static __forceinline void* Call_sub_0000000140095340() { return (void*)sub_0000000140095340(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095500();   // 0x0000000140095500
static __forceinline void* Call_sub_0000000140095500() { return (void*)sub_0000000140095500(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400956C0();   // 0x00000001400956C0
static __forceinline void* Call_sub_00000001400956C0() { return (void*)sub_00000001400956C0(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095880();   // 0x0000000140095880
static __forceinline void* Call_sub_0000000140095880() { return (void*)sub_0000000140095880(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095A40();   // 0x0000000140095A40
static __forceinline void* Call_sub_0000000140095A40() { return (void*)sub_0000000140095A40(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095C00();   // 0x0000000140095C00
static __forceinline void* Call_sub_0000000140095C00() { return (void*)sub_0000000140095C00(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095D20();   // 0x0000000140095D20
static __forceinline void* Call_sub_0000000140095D20() { return (void*)sub_0000000140095D20(); }
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094A10();   // 0x0000000140094A10
static __forceinline void* Call_sub_0000000140094A10() { return (void*)sub_0000000140094A10(); }
int sub_00000001407B2D20(void*);   // 0x00000001407B2D20
// iblis: differs the debug build's source gives it this prototype
static __forceinline void* sub_0000000142A481A0(void* a0) { return (void*)((dbg_142A481A0::Object_142A481A0*)a0)->sub_0000000142A481A0(); }
static __forceinline void* sub_0000000143776500(void* a0, char a1) { return (void*)dbg_143776500::sub_0000000143776500((unsigned long long)(unsigned long long)a0, a1); }
int atoi(char const*);   // 0x00000001414E7C80
static __forceinline int Call_atoi(void* a0) { return (int)atoi((char const*)a0); }
static __forceinline void sub_0000000143C38440(void* a0, int a1) { dbg_143C38440::sub_0000000143C38440((dbg_143C38440::Object_143C2DE10*)a0, a1); }
static __forceinline void sub_0000000143C38480(void* a0, int a1) { dbg_143C38480::sub_0000000143C38480((dbg_143C38480::Object_143C2DF90*)a0, a1); }
static __forceinline void sub_0000000143C384C0(void* a0, int a1) { dbg_143C384C0::sub_0000000143C384C0((dbg_143C384C0::Object_143C2DD90*)a0, a1); }
static __forceinline void sub_0000000143C38500(void* a0, int a1) { dbg_143C38500::sub_0000000143C38500((dbg_143C38500::Object_143C191D0*)a0, a1); }
static __forceinline void sub_0000000143C38540(void* a0, int a1) { dbg_143C38540::sub_0000000143C38540((dbg_143C38540::Object_143BFF7D0*)a0, a1); }
static __forceinline void sub_0000000143C38580(Object_143C38580* a0, unsigned char a1) { dbg_143C38580::sub_0000000143C38580((dbg_143C38580::Object_143C38580*)a0, (unsigned char)a1); }
static __forceinline void sub_0000000143C385C0(void* a0, int a1) { dbg_143C385C0::sub_0000000143C385C0((dbg_143C385C0::Object_143C192C0*)a0, a1); }
static __forceinline void sub_0000000143C38600(Object_143C38600* a0, int a1) { dbg_143C38600::sub_0000000143C38600((dbg_143C38600::Object_143C38600*)a0, a1); }
static __forceinline void sub_0000000143C38640(void* a0, int a1) { dbg_143C38640::sub_0000000143C38640((dbg_143C38640::Object_143C2E0D0*)a0, a1); }
static __forceinline void sub_0000000143C38680(void* a0, int a1) { dbg_143C38680::sub_0000000143C38680((dbg_143C38680::Object_14057B250*)a0, a1); }
static __forceinline void sub_0000000143C386C0(void* a0, int a1) { dbg_143C386C0::sub_0000000143C386C0((dbg_143C386C0::Object_14057B210*)a0, a1); }
static __forceinline void sub_0000000143C38E00(void* a0, int a1) { dbg_143C38E00::sub_0000000143C38E00((dbg_143C38E00::Object_14050A330*)a0, a1); }
static __forceinline void sub_0000000143C38E40(void* a0, int a1) { dbg_143C38E40::sub_0000000143C38E40((dbg_143C38E40::Object_143BFF570*)a0, a1); }
static __forceinline void sub_0000000143C38E80(void* a0, int a1) { dbg_143C38E80::sub_0000000143C38E80((dbg_143C38E80::Object_143BFFE90*)a0, a1); }
static __forceinline void sub_0000000143C38EC0(Object_143C38EC0* a0, int a1) { dbg_143C38EC0::sub_0000000143C38EC0((dbg_143C38EC0::Object_143C38EC0*)a0, a1); }
static __forceinline void sub_0000000143C38F00(Object_143C38F00* a0, unsigned char a1) { dbg_143C38F00::sub_0000000143C38F00((dbg_143C38F00::Object_143C38F00*)a0, (unsigned char)a1); }
static __forceinline void sub_0000000143C38F40(Object_143C38F40* a0, unsigned char a1) { dbg_143C38F40::sub_0000000143C38F40((dbg_143C38F40::Object_143C38F40*)a0, (unsigned char)a1); }
static __forceinline void sub_0000000143C38F80(void* a0, int a1) { dbg_143C38F80::sub_0000000143C38F80((dbg_143C38F80::Object_1404E5F40*)a0, a1); }
static __forceinline void sub_0000000143C38FC0(void* a0, int a1) { dbg_143C38FC0::sub_0000000143C38FC0((dbg_143C38FC0::Object_14057B290*)a0, a1); }
static __forceinline void sub_0000000143C39000(void* a0, int a1) { dbg_143C39000::sub_0000000143C39000((dbg_143C39000::Object_14057B1D0*)a0, a1); }
static __forceinline void sub_0000000143C39040(void* a0, int a1) { dbg_143C39040::sub_0000000143C39040((dbg_143C39040::Object_1404E5F00*)a0, a1); }
static __forceinline void sub_0000000143C39080(void* a0, int a1) { dbg_143C39080::sub_0000000143C39080((dbg_143C39080::Object_143C2DF10*)a0, a1); }
static __forceinline void sub_0000000143C390C0(void* a0, int a1) { dbg_143C390C0::sub_0000000143C390C0((dbg_143C390C0::Object_143BFFE50*)a0, a1); }
static __forceinline void sub_0000000143C39100(void* a0, int a1) { dbg_143C39100::sub_0000000143C39100((dbg_143C39100::Object_143C2DE50*)a0, a1); }
static __forceinline void sub_0000000143C39140(void* a0, int a1) { dbg_143C39140::sub_0000000143C39140((dbg_143C39140::Object_143BFFFD0*)a0, a1); }
static __forceinline void sub_0000000143C39180(void* a0, int a1) { dbg_143C39180::sub_0000000143C39180((dbg_143C39180::Object_143C2DF50*)a0, a1); }
static __forceinline void sub_0000000143C391C0(Object_143C391C0* a0, unsigned char a1) { dbg_143C391C0::sub_0000000143C391C0((dbg_143C391C0::Object_143C391C0*)a0, (unsigned char)a1); }
static __forceinline void sub_0000000143C39200(void* a0, int a1) { dbg_143C39200::sub_0000000143C39200((dbg_143C39200::Object_143BFFF90*)a0, a1); }
static __forceinline void* sub_0000000143E8BD40(void* a0) { return (void*)dbg_143E8BD40::sub_0000000143E8BD40((void*)a0); }

// 0x0000000140C1DCA0
void sub_0000000140C1DCA0(Object_143C38600* pArg1)
{
    Object_143E87920* pLocal1 = (Object_143E87920*)sub_0000000142A481A0(Call_sub_0000000140093DA0());
    if (pLocal1)
    {
        unsigned long long nLocal2 = strlen((const char*)pLocal1);
        if (nLocal2 != 0)
        {
            long long delimLocation = (long long)sub_0000000143776500(pLocal1, 120);
            BC_ASSERT_MESSAGE(delimLocation, "The screen resolution format is malformed expected x");
            if (delimLocation != 0)
            {
                unsigned long long nLocal3 = delimLocation - (long long)pLocal1;
                unsigned char validDelim = nLocal3 + 1 < nLocal2 ? true : false;
                BC_ASSERT_MESSAGE(validDelim, "The screen resolution format is malformed expected x");
                unsigned char validScreenResolutionFormat = nLocal2 != 0 && nLocal3 < strlen((const char*)pLocal1) ? true : false;
                BC_ASSERT_MESSAGE(validScreenResolutionFormat, "The screen resolution format is malformed expected x");
                if (validDelim && validScreenResolutionFormat)
                {
                    Object_143E87920_1 tLocal4 = {};
                    memcpy(&tLocal4, (const void*)(&pLocal1->an00[0]), nLocal3);
                    int nLocal5 = Call_atoi(&tLocal4);
                    sub_0000000143E8BD40(&tLocal4);
                    memcpy(&tLocal4, (const void*)(&pLocal1->an01[nLocal3]), nLocal2);
                    int nLocal6 = Call_atoi(&tLocal4);
                    sub_0000000143C39000(pArg1, nLocal5);
                    sub_0000000143C38FC0(pArg1, nLocal6);
                }
            }
        }
    }
    switch (sub_00000001407B2D20(Call_sub_00000001400941B0()))
    {
    case 0:
        sub_0000000143C386C0(pArg1, 640);
        sub_0000000143C38680(pArg1, 480);
        break;
    case 1:
        sub_0000000143C386C0(pArg1, 800);
        sub_0000000143C38680(pArg1, 600);
    }
    sub_0000000143C39040(pArg1, sub_00000001407B2D20(Call_sub_0000000140093620()));
    sub_0000000143C38E00(pArg1, sub_00000001407B2D20(sub_0000000140093760()));
    sub_0000000143C38540(pArg1, sub_00000001407B2D20(Call_sub_0000000140093C20()));
    sub_0000000143C38600(pArg1, sub_00000001407B2D20(Call_sub_0000000140094A10()));
    sub_0000000143C38E40(pArg1, sub_00000001407B2D20(sub_0000000140093890()));
    sub_0000000143C38EC0((Object_143C38EC0*)pArg1, sub_00000001407B2D20(sub_00000001400939C0()));
    sub_0000000143C38E80(pArg1, sub_00000001407B2D20(sub_0000000140093AF0()));
    sub_0000000143C38F00((Object_143C38F00*)pArg1, sub_00000001407B2D20(Call_sub_0000000140094560()) ? true : false);
    sub_0000000143C38F40((Object_143C38F40*)pArg1, sub_00000001407B2D20(Call_sub_0000000140094610()) ? true : false);
    sub_0000000143C391C0((Object_143C391C0*)pArg1, sub_00000001407B2D20(Call_sub_0000000140094720()) ? true : false);
    sub_0000000143C38580((Object_143C38580*)pArg1, sub_00000001407B2D20(Call_sub_0000000140095D20()) ? true : false);
    sub_0000000143C38F80(pArg1, sub_00000001407B2D20(Call_sub_0000000140094440()));
    sub_0000000143C39200(pArg1, sub_00000001407B2D20(Call_sub_0000000140094CE0()));
    sub_0000000143C38640(pArg1, sub_00000001407B2D20(Call_sub_0000000140094840()));
    sub_0000000143C39140(pArg1, sub_00000001407B2D20(Call_sub_0000000140094F40()));
    sub_0000000143C39100(pArg1, sub_00000001407B2D20(Call_sub_0000000140095100()));
    sub_0000000143C38440(pArg1, sub_00000001407B2D20(Call_sub_0000000140095220()));
    sub_0000000143C38500(pArg1, sub_00000001407B2D20(Call_sub_0000000140095340()));
    sub_0000000143C385C0(pArg1, sub_00000001407B2D20(Call_sub_0000000140095500()));
    sub_0000000143C384C0(pArg1, sub_00000001407B2D20(Call_sub_00000001400956C0()));
    sub_0000000143C39180(pArg1, sub_00000001407B2D20(Call_sub_0000000140095880()));
    sub_0000000143C39080(pArg1, sub_00000001407B2D20(Call_sub_0000000140095A40()));
    sub_0000000143C38480(pArg1, sub_00000001407B2D20(Call_sub_0000000140095C00()));
    sub_0000000143C390C0(pArg1, sub_00000001407B2D20(Call_sub_0000000140094090()));
}
