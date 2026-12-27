// The Debug build's source for this function (Iblis-2R-Debug 0x143CC9900) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
namespace dbg_140336270 {
struct Interface_1416D7770
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
static __forceinline void* Call_sub_0000000140B3AC60() { return (void*)sub_0000000140B3AC60(); }

static __forceinline void sub_0000000140336270(void* pArg1, void* pArg2)
{
    void* pLocal1 = Call_sub_0000000140B3AC60();
    ((Interface_1416D7770*)pLocal1)->vf4(pArg2);
}

}
namespace dbg_1403359D0 {
struct Object_1403359D0;
struct Object_1403359D0
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    unsigned long long n10;                 // 0x10
};

static __forceinline void sub_0000000140336270(void* a0, void* a1) { dbg_140336270::sub_0000000140336270((void*)a0, (void*)a1); }

static __forceinline void sub_00000001403359D0(Object_1403359D0* pArg1)
{
    if (!(pArg1->n10 >> 63 & 1))
        sub_0000000140336270(pArg1, pArg1->p00);
}

}
namespace dbg_140335510 {
struct UNIT;

static __forceinline UNIT* sub_00000001403359D0(UNIT* a0) { dbg_1403359D0::sub_00000001403359D0((dbg_1403359D0::Object_1403359D0*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140335510(UNIT* pUnit)
{
    return sub_00000001403359D0(pUnit);
}

}
namespace dbg_140386370 {
struct UNIT;

static __forceinline UNIT* sub_0000000140335510(UNIT* a0) { return (UNIT*)dbg_140335510::sub_0000000140335510((dbg_140335510::UNIT*)a0); }

static __forceinline UNIT* sub_0000000140386370(UNIT* pUnit)
{
    return sub_0000000140335510(pUnit);
}

}
namespace dbg_140336310 {
static __forceinline void* sub_0000000140336310(char* pArg1)
{
    return *pArg1 ? (void*)strlen(pArg1) : nullptr;
}

}
namespace dbg_140384160 {
struct Object_140384160;
struct Object_140384160
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};

static __forceinline void* sub_0000000140336310(void* a0) { return (void*)dbg_140336310::sub_0000000140336310((char*)a0); }

namespace blz { namespace string {
static __forceinline void* from_c_str(Object_140384160* pArg1, void* pArg2)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = sub_0000000140336310(pArg2);
    return pArg1;
}
}}

}
namespace dbg_1403BFE60 {
struct Object_14038C1A0;
struct Object_14038C1A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

void* assign(void*, void*, void*);   // 0x00000001400648B0
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_00000001403BFE60(void* pArg1, Object_14038C1A0* pArg2)
{
    return assign(pArg1, pArg2->p00, pArg2->p08);
}

}
namespace dbg_143CC9B70 {
static __forceinline bool sub_0000000143CC9B70(void* pArg1, unsigned long long nArg2, long long* pArg3, long long* pArg4)
{
    bool bLocal1 = false;
    *pArg3 = nArg2 - nArg2 % 120;
    *pArg4 = nArg2 / 120 % 5;
    bLocal1 = true;
    return bLocal1;
}

}
namespace dbg_140335370 {
static __forceinline void* sub_0000000140335370(void* pValue)
{
    return pValue;
}

}
namespace dbg_140472B30 {
static __forceinline void* sub_0000000140472B30(void* pValue)
{
    return pValue;
}

}
namespace dbg_143CD3B70 {
struct Object_143CD3B70;
struct Object_143CD3B70
{
    char _unk0x00[0x58];
    unsigned char n58;                      // 0x58
};

static __forceinline void* sub_0000000140335370(void* a0) { return (void*)dbg_140335370::sub_0000000140335370((void*)a0); }
struct String_140076EE0;
String_140076EE0* sub_0000000140076EE0(String_140076EE0*, char const*);   // 0x0000000140076EE0
static __forceinline void* Call_sub_0000000140076EE0(void* a0, void* a1, void* a2) { return (void*)sub_0000000140076EE0((String_140076EE0*)a0, (char const*)a1); }
static __forceinline void* sub_0000000140472B30(void* a0) { return (void*)dbg_140472B30::sub_0000000140472B30((void*)a0); }
struct String_1400357E0;
struct View_140488DA0;
String_1400357E0* sub_0000000140488DA0(String_1400357E0*, View_140488DA0 const*);   // 0x0000000140488DA0
static __forceinline void* Call_sub_0000000140488DA0(void* a0, void* a1) { return (void*)sub_0000000140488DA0((String_1400357E0*)a0, (View_140488DA0 const*)a1); }

static __forceinline void* sub_0000000143CD3B70(Object_143CD3B70* pArg1, void* pArg2, void* pArg3)
{
    if (pArg1->n58)
    {
        Object_143CD3B70* pLocal1 = pArg1;
        Call_sub_0000000140488DA0(pArg2, pLocal1);
        return pArg2;
    }
    int nLocal2;
    void* pLocal3 = sub_0000000140335370(&nLocal2);
    void* pLocal4 = *(void**)sub_0000000140472B30(pArg3);
    Call_sub_0000000140076EE0(pArg2, pLocal4, pLocal3);
    return pArg2;
}

}
namespace dbg_143CD7610 {
struct Object_14040E680;
struct Object_14040E680
{
    char _unk0x00[0x4];
    bool b04;                               // 0x04
};

static __forceinline bool sub_0000000143CD7610(Object_14040E680* pArg1)
{
    return pArg1->b04;
}

}
namespace dbg_143CD7730 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14040E730;
struct Object_14040E730
{
    char _unk0x00[0x4];
    unsigned char n04;                      // 0x04
};

static __forceinline void* sub_0000000143CD7730(Object_14040E730* pArg1)
{
    BC_ASSERT_TEXT(pArg1->n04, "m_init");
    void* pLocal1 = pArg1;
    return pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_143CCF520 {
static __forceinline bool sub_0000000143CD7610(void* a0) { return dbg_143CD7610::sub_0000000143CD7610((dbg_143CD7610::Object_14040E680*)a0); }
static __forceinline void* sub_0000000143CD7730(void* a0) { return (void*)dbg_143CD7730::sub_0000000143CD7730((dbg_143CD7730::Object_14040E730*)a0); }

static __forceinline unsigned char sub_0000000143CCF520(void* pArg1, void* pArg2)
{
    return (unsigned char)(sub_0000000143CD7610(pArg1) && sub_0000000143CD7610(pArg2) ? *(int*)sub_0000000143CD7730(pArg1) == *(int*)sub_0000000143CD7730(pArg2) ? 1 : 0 : sub_0000000143CD7610(pArg1) == sub_0000000143CD7610(pArg2) ? 1 : 0);
}

}
namespace dbg_143CD7290 {
enum class Byte : unsigned char {};
struct Object_143CD7290;
struct Object_143CD7290_1;
struct Object_143CD7290_1
{
    void* p00;                              // 0x00
    unsigned char n08;                      // 0x08
    unsigned char n09;                      // 0x09
    char _unk0x0A[0x2];
    unsigned char n0C;                      // 0x0C
};
struct Object_143CD7290
{
    void* p00;                              // 0x00
    unsigned char n08;                      // 0x08
    unsigned char n09;                      // 0x09
    char _unk0x0A[0x2];
    unsigned char n0C;                      // 0x0C
};

static __forceinline bool sub_0000000143CCF520(void* a0, void* a1) { return (bool)dbg_143CCF520::sub_0000000143CCF520((void*)a0, (void*)a1); }

static __forceinline bool sub_0000000143CD7290(Object_143CD7290* pArg1, Object_143CD7290_1* pArg2)
{
    return pArg1->p00 == pArg2->p00 && Byte(pArg1->n08) == Byte(pArg2->n08) && pArg1->n09 == pArg2->n09 && sub_0000000143CCF520(&pArg1->n0C, &pArg2->n0C);
}

}
struct Object_140384160;
struct Object_143CD3B70;
struct Object_143CD7290;
struct Object_143CD7290_1;
struct Object_143CC9900;
struct Object_143CC9900_1;
struct Object_143CC9900_2;
struct Object_143CC9900_3;
struct Object_143CC9900_4;
struct Object_143CC9900_5;
struct Object_143CC9900_6;
struct Object_143CC9900_7;
struct Object_143CC9900_3
{
    long long _unk0x00[3610];
};
struct Object_143CC9900
{
    char _unk0x00[0xBC08];
    Object_143CC9900_3 aBC08[1];
};
struct Object_143CC9900_2
{
    long long _unk0x00[30];
};
struct Object_143CC9900_1
{
    char _unk0x00[0x50];
    Object_143CC9900_2 a50[1];
};
struct Object_143CC9900_4
{
    int n00;                            // 0x00
    char _unk0x04[0xC];
    void* p10;                          // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    void* p20;                          // 0x20
    unsigned char n28;                  // 0x28
    char _unk0x29[0x7];
    unsigned char n30;                  // 0x30
    char _unk0x31[0x4F];
    unsigned char n80;                  // 0x80
};
struct Object_143CC9900_5
{
    unsigned char n00;                  // 0x00
    char _unk0x01[0x27];
    unsigned char n28;                  // 0x28
    char _unk0x29[0x37];
    void* p60;                          // 0x60
    unsigned short n68;                 // 0x68
    char _unk0x6A[0x2];
    int n6C;                            // 0x6C
    int n70;                            // 0x70
    char _unk0x74[0x4];
    void* p78;                          // 0x78
};
struct Object_143CC9900_6
{
    void* _unk0x00[2];
};
struct Object_143CC9900_7
{
    long long _unk0x00[12];
};

struct Inner_141472710
{
    __forceinline ~Inner_141472710() { dbg_140386370::sub_0000000140386370((dbg_140386370::UNIT*)this); }
    void* _unk0x00[1];
};
static __forceinline void* from_c_str(Object_140384160* a0, void* a1) { return (void*)dbg_140384160::blz::string::from_c_str((dbg_140384160::Object_140384160*)a0, (void*)a1); }
void* MoveFrom(void*, void*);   // 0x000000014007A040
// iblis: differs the debug build's source gives it this prototype
static __forceinline void* Erase(void* a0, void* a1) { return (void*)dbg_1403BFE60::sub_00000001403BFE60((void*)a0, (dbg_1403BFE60::Object_14038C1A0*)a1); }
struct StringView_1401A9400;
void* sub_0000000140477D70(StringView_1401A9400 const*);   // 0x0000000140477D70
static __forceinline void* Call_sub_0000000140477D70(void* a0) { return (void*)sub_0000000140477D70((StringView_1401A9400 const*)a0); }
static __forceinline bool sub_0000000143CC9B70(void* a0, unsigned long long a1, long long* a2, long long* a3) { return dbg_143CC9B70::sub_0000000143CC9B70((void*)a0, (unsigned long long)a1, (long long*)a2, (long long*)a3); }
static __forceinline void* sub_0000000143CD3B70(Object_143CD3B70* a0, void* a1, void* a2) { return (void*)dbg_143CD3B70::sub_0000000143CD3B70((dbg_143CD3B70::Object_143CD3B70*)a0, (void*)a1, (void*)a2); }
static __forceinline bool sub_0000000143CD7290(Object_143CD7290* a0, Object_143CD7290_1* a1) { return dbg_143CD7290::sub_0000000143CD7290((dbg_143CD7290::Object_143CD7290*)a0, (dbg_143CD7290::Object_143CD7290_1*)a1); }

// 0x0000000140BA2C60
int sub_0000000140BA2C60(Object_143CC9900* pArg1, void* pArg2, unsigned long long nArg3, Object_143CC9900_5* pArg4)
{
    int nLocal1 = 2;
    long long nLocal2;
    long long nLocal3;
    if (sub_0000000143CC9B70(pArg1, nArg3, &nLocal2, &nLocal3))
    {
        unsigned long long nLocal4 = nArg3 - *(long long*)((char*)pArg1 + nLocal3 * 0x70D0 + 48152);
        if (sub_0000000143CD7290((Object_143CD7290*)pArg2, (Object_143CD7290_1*)((char*)pArg1 + 48176 + nLocal3 * 28880)) && nLocal4 < 120)
        {
            if (*(int*)((char*)pArg1 + nLocal3 * 0x70D0 + 48144) == 3)
            {
                Object_143CC9900_4* pLocal5 = (Object_143CC9900_4*)(&((Object_143CC9900_1*)(&pArg1->aBC08[nLocal3]))->a50[nLocal4]);
                nLocal1 = pLocal5->n00;
                if (pLocal5->n00 == 3)
                {
                    Erase(&pArg4->n00, &pLocal5->n30);
                    void* pLocal6 = &pLocal5->n80;
                    Object_143CC9900_6 tLocal8;
                    void* pLocal7 = &tLocal8;
                    void* pLocal9 = Call_sub_0000000140477D70(from_c_str((Object_140384160*)pLocal7, (void*)"UnknownLeaderboardName"));
                    Object_143CC9900_7 tLocal10;
                    MoveFrom(&pArg4->n28, sub_0000000143CD3B70((Object_143CD3B70*)pLocal6, &tLocal10, &pLocal9));
                    ((Inner_141472710*)(&tLocal10))->Inner_141472710::~Inner_141472710();
                    pArg4->p78 = pLocal5->p20;
                    pArg4->n70 = pLocal5->n1C;
                    pArg4->n6C = pLocal5->n18;
                    pArg4->p60 = pLocal5->p10;
                    if (pLocal5->n28)
                    {
                        pArg4->n68 = (unsigned short)(pArg4->n68 | 8);
                    }
                }
            }
            else
            {
                nLocal1 = *(int*)((char*)pArg1 + nLocal3 * 0x70D0 + 48144);
            }
        }
    }
    return nLocal1;
}
