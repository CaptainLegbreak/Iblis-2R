// The Debug build's source for this function (Iblis-2R-Debug 0x1404FA4E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
#include "intrin.h"
#include <intrin.h>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_1403341C0 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000141C780F0;   // 0x0000000141C780F0

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_0000000141C780F0;
}

}
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_140A6A010 {
struct Object_140A6A010;
struct Object_140A6A010
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    short n08;                              // 0x08
    short n0A;                              // 0x0A
    int n0C;                                // 0x0C
};

static __forceinline void* sub_0000000140A6A010(Object_140A6A010* pArg1)
{
    pArg1->n00 = 4;
    pArg1->n04 = 255;
    pArg1->n08 = 0;
    pArg1->n0A = 0;
    pArg1->n0C = 0;
    return pArg1;
}

}
namespace dbg_140336690 {
enum class Byte : unsigned char {};
struct D2ClientGlobalsStrc
{
    char _unk0x00[0xDCC];
    unsigned char nDCC;                     // 0xDCC
};

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams() { return (D2ClientGlobalsStrc*)dbg_1403341C0::GetGlobalInitParams(); }

static __forceinline bool sub_0000000140336690()
{
    return Byte(GetGlobalInitParams()->nDCC) != Byte(0) ? true : false;
}

}
namespace dbg_140336790 {
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
static __forceinline bool sub_0000000140336690() { return dbg_140336690::sub_0000000140336690(); }

static __forceinline bool sub_0000000140336790()
{
    return sub_0000000140336690() || (*(bool*)&g_0000000141DCF25F);
}

}
namespace dbg_140388900 {
#define BC_ASSERT(...) ((void)0)
struct sub_0000000140388900_Object;

struct sub_0000000140388900_UniquePtr
{
    sub_0000000140388900_Object* m_pointer;                   // +0x00

    sub_0000000140388900_Object* operator->() const;
};

__forceinline sub_0000000140388900_Object* sub_0000000140388900_UniquePtr::operator->() const
{
    BC_ASSERT(m_pointer);
    return m_pointer;
}
#undef BC_ASSERT
}
namespace dbg_14036B020 {
struct D2TerrorZoneTableStrc
{
    char _unk0x00[0x5C];
    unsigned char b5C;                                         // +0x5C
};

template <typename T>
struct TerrorZoneUniquePtr
{
    T* m_pointer;

    __forceinline T* operator->() const { return (T*)((dbg_140388900::sub_0000000140388900_UniquePtr*)this)->operator->(); }
};

struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline unsigned char sub_000000014036B020()
{
    return (*(TerrorZoneUniquePtr<D2TerrorZoneTableStrc>*)&g_0000000141D22448)->b5C;
}

}
namespace dbg_140388880 {
struct sub_0000000140388880_Object
{
    long long field;    // +0x0
};

static __forceinline bool sub_0000000140388880(sub_0000000140388880_Object* pObject)
{
    return pObject->field != 0;
}

}
namespace dbg_14037A5C0 {
static __forceinline bool sub_0000000140388880(void* a0) { return dbg_140388880::sub_0000000140388880((dbg_140388880::sub_0000000140388880_Object*)a0); }

static __forceinline bool sub_000000014037A5C0(void* pArg1, void* pArg2)
{
    return sub_0000000140388880(pArg1);
}

}
namespace dbg_14036B040 {
enum class E8 : unsigned char {};

struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
static __forceinline unsigned char sub_000000014036B020() { return (unsigned char)dbg_14036B020::sub_000000014036B020(); }
static __forceinline bool sub_000000014037A5C0(void* a0, void* a1) { return dbg_14037A5C0::sub_000000014037A5C0((void*)a0, (void*)a1); }

static __forceinline bool sub_000000014036B040()
{
    if (sub_000000014037A5C0(((char*)&g_0000000141D22448), 0))
    {
        return (E8)sub_000000014036B020() == (E8)1;
    }
    return false;
}

}
namespace dbg_140410B20 {
static __forceinline long long sub_0000000140410B20(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_14040CA40 {
struct Object_140356B90;
struct Object_140356B90
{
    char _unk0x00[0x110];
    unsigned char n110;                     // 0x110
};

static __forceinline void sub_0000000140410B20(void* a0) { dbg_140410B20::sub_0000000140410B20((char*)a0); }

static __forceinline void sub_000000014040CA40(Object_140356B90* pArg1)
{
    sub_0000000140410B20(&pArg1->n110);
}

}
namespace dbg_14040E4E0 {
static __forceinline bool sub_000000014040E4E0(void** pArg1, void** pArg2)
{
    return *pArg1 != *pArg2;
}

}
namespace dbg_14040CFA0 {
static __forceinline void* sub_000000014040CFA0(void* pValue)
{
    return pValue;
}

}
namespace dbg_14040E6A0 {
struct Object_1403574F0;
struct Object_1403574F0
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_000000014040CFA0(void* a0) { return (void*)dbg_14040CFA0::sub_000000014040CFA0((void*)a0); }

static __forceinline void* sub_000000014040E6A0(Object_1403574F0** pArg1)
{
    return sub_000000014040CFA0(&(*pArg1)->n08);
}

}
namespace dbg_14040E6D0 {
#define BC_ASSERT(...) ((void)0)
struct sub_000000014040E6D0_Object;

struct sub_000000014040E6D0_UniquePtr
{
    sub_000000014040E6D0_Object* m_pointer;                   // +0x00

    sub_000000014040E6D0_Object* operator->() const;
};

__forceinline sub_000000014040E6D0_Object* sub_000000014040E6D0_UniquePtr::operator->() const
{
    BC_ASSERT(m_pointer);
    return m_pointer;
}
#undef BC_ASSERT
}
namespace dbg_14040D7D0 {
struct Object_1403554F0;
struct Object_1403554F0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

static __forceinline void* sub_000000014040D7D0(Object_1403554F0* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = pArg3;
    pArg1->p10 = pArg4;
    return pArg1;
}

}
namespace dbg_1404106D0 {
struct Object_140E9CB70;
struct Object_140E9CB70
{
    unsigned long long n00;             // 0x00
    void* p08;                          // 0x08
};

static __forceinline void* sub_000000014040D7D0(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14040D7D0::sub_000000014040D7D0((dbg_14040D7D0::Object_1403554F0*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline void* sub_00000001404106D0(Object_140E9CB70* pArg1, void* pArg2)
{
    sub_000000014040D7D0(pArg2, 0, (void**)pArg1->p08 + (pArg1->n00), (void**)pArg1->p08 + (pArg1->n00));
    return pArg2;
}

}
namespace dbg_1403EE4D0 {
static __forceinline void* sub_00000001403EE4D0(unsigned long long nArg1)
{
    nArg1 ^= nArg1 >> 33;
    nArg1 *= -49064778989728563LL;
    nArg1 ^= nArg1 >> 33;
    nArg1 *= -4265267296055464877LL;
    nArg1 ^= nArg1 >> 33;
    return (void*)nArg1;
}

}
namespace dbg_1403EE580 {
struct UNIT;

static __forceinline UNIT* sub_00000001403EE4D0(UNIT* a0) { return (UNIT*)dbg_1403EE4D0::sub_00000001403EE4D0((unsigned long long)(unsigned long long)a0); }

static __forceinline UNIT* sub_00000001403EE580(UNIT* pUnit)
{
    return sub_00000001403EE4D0(pUnit);
}

}
namespace dbg_14040EF10 {
static __forceinline void* sub_00000001403EE580(void* a0) { return (void*)dbg_1403EE580::sub_00000001403EE580((dbg_1403EE580::UNIT*)a0); }

static __forceinline void* sub_000000014040EF10(void* pArg1, void** pArg2)
{
    return sub_00000001403EE580(*pArg2);
}

}
namespace dbg_14040FEB0 {
static __forceinline void* sub_000000014040FEB0(void* pUnused0, void* pValue)
{
    return pValue;
}

}
namespace dbg_14040FB60 {
static __forceinline void* sub_000000014040FB60(void* pUnused0, void* pValue)
{
    return pValue;
}

}
namespace dbg_14040D340 {
static __forceinline void* sub_000000014040D340(void* pValue)
{
    return pValue;
}

}
namespace dbg_14040FB80 {
struct Object_140E9C7E0;
struct Object_140E9C7E0_1;
struct Object_140E9C7E0
{
    void* p00;                          // 0x00
};
struct Object_140E9C7E0_1
{
    char _unk0x00[0x8];
    unsigned char n08;                  // 0x08
};

bool sub_000000014040EF40(void*, void*, void*);
static __forceinline void sub_000000014040FB60(void* a0, void* a1) { dbg_14040FB60::sub_000000014040FB60((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014040D340(void* a0) { return (void*)dbg_14040D340::sub_000000014040D340((void*)a0); }

static __forceinline void* sub_000000014040FB80(void* pArg1, void* pArg2, void* pArg3)
{
    int nLocal1;
    sub_000000014040FB60(pArg1, &nLocal1);
    Object_140E9C7E0* pLocal2 = (Object_140E9C7E0*)pArg2;
    Object_140E9C7E0_1* pLocal3 = (Object_140E9C7E0_1*)pLocal2->p00;
    while (pLocal3)
    {
        if (sub_000000014040EF40(&nLocal1, pArg3, sub_000000014040D340(&pLocal3->n08)))
        {
            break;
        }
        pLocal2 = (Object_140E9C7E0*)pLocal3;
        pLocal3 = (Object_140E9C7E0_1*)pLocal2->p00;
    }
    return pLocal2;
}

}
namespace dbg_14040FC40 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140E9C8A0;
struct Object_140E9C8A0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};

static __forceinline void* sub_000000014040FC40(Object_140E9C8A0* pArg1, void* pArg2)
{
    BC_ASSERT_TEXT(pArg1->p08, "m_buckets");
    return (void**)pArg1->p08 + (((long long)pArg2 & (long long)((char*)pArg1->p00 - 1)));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140410880 {
struct Object_140E9CBE0;
struct Object_140E9CBE0
{
    long long n00;                          // 0x00
    void** p08;                             // 0x08
};

static __forceinline void* sub_000000014040EF10(void* a0, short* a1) { return (void*)dbg_14040EF10::sub_000000014040EF10((void*)a0, (void**)a1); }
static __forceinline void* sub_000000014040FEB0(void* a0, void* a1) { return (void*)dbg_14040FEB0::sub_000000014040FEB0((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014040D7D0(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14040D7D0::sub_000000014040D7D0((dbg_14040D7D0::Object_1403554F0*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_000000014040FB80(void* a0, void* a1, void* a2) { return (void*)dbg_14040FB80::sub_000000014040FB80((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void* sub_000000014040FC40(void* a0, void* a1) { return (void*)dbg_14040FC40::sub_000000014040FC40((dbg_14040FC40::Object_140E9C8A0*)a0, (void*)a1); }

static __forceinline void* sub_0000000140410880(Object_140E9CBE0* pArg1, void* pArg2, void* pArg3)
{
    if (!pArg1->p08)
    {
        sub_000000014040D7D0(pArg2, nullptr, &pArg1->p08[pArg1->n00], &pArg1->p08[pArg1->n00]);
        return pArg2;
    }
    unsigned char nLocal1;
    sub_000000014040FEB0(pArg1, &nLocal1);
    void* pLocal2 = sub_000000014040FC40(pArg1, sub_000000014040EF10(&nLocal1, (short*)pArg3));
    void** pLocal3 = (void**)sub_000000014040FB80(pArg1, pLocal2, pArg3);
    void* pLocal4 = *pLocal3;
    if (!pLocal4)
        pLocal2 = &pArg1->p08[pArg1->n00];
    sub_000000014040D7D0(pArg2, pLocal4, pLocal2, &pArg1->p08[pArg1->n00]);
    return pArg2;
}

}
namespace dbg_14040C970 {
struct Object_14040C970;
struct Object_14040C970_1;
struct Object_14040C970_2;
struct Object_14040C970_2
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};
struct Object_14040C970_1
{
    void* _unk0x00[3];
};
struct Object_14040C970
{
    void* _unk0x00[3];
};

static __forceinline void* sub_000000014040CA40(void* a0) { dbg_14040CA40::sub_000000014040CA40((dbg_14040CA40::Object_140356B90*)a0); return (void*)0; }
static __forceinline bool sub_000000014040E4E0(void* a0, void* a1) { return dbg_14040E4E0::sub_000000014040E4E0((void**)a0, (void**)a1); }
static __forceinline void* sub_000000014040E6A0(void* a0) { return (void*)dbg_14040E6A0::sub_000000014040E6A0((dbg_14040E6A0::Object_1403574F0**)a0); }
static __forceinline void* sub_000000014040E6D0(void* a0) { return (void*)((dbg_14040E6D0::sub_000000014040E6D0_UniquePtr*)a0)->operator->(); }
static __forceinline void* sub_00000001404106D0(void* a0, void* a1) { return (void*)dbg_1404106D0::sub_00000001404106D0((dbg_1404106D0::Object_140E9CB70*)a0, (void*)a1); }
static __forceinline void* sub_0000000140410880(void* a0, void* a1, void* a2) { return (void*)dbg_140410880::sub_0000000140410880((dbg_140410880::Object_140E9CBE0*)a0, (void*)a1, (void*)a2); }

static __forceinline bool sub_000000014040C970(void* pArg1, void* pArg2)
{
    void* pLocal1 = pArg1;
    void* pLocal2 = pArg2;
    Object_14040C970 tLocal3;
    sub_0000000140410880(pLocal1, &tLocal3, &pLocal2);
    void* pLocal4 = pArg1;
    Object_14040C970_1 tLocal5;
    return sub_000000014040E4E0(&tLocal3, sub_00000001404106D0(pLocal4, &tLocal5)) ? *(bool*)sub_000000014040CA40(sub_000000014040E6D0(&((Object_14040C970_2*)sub_000000014040E6A0(&tLocal3))->n08)) : false;
}

}
namespace dbg_140453380 {
static __forceinline bool sub_0000000140453380(void* pArg1)
{
    return false;
}

}
namespace dbg_14045F2E0 {
static __forceinline void* sub_000000014045F2E0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140335550 {
static __forceinline void* sub_0000000140335550(void* pUnused0, void* pValue)
{
    return pValue;
}

}
namespace dbg_140455C70 {
static __forceinline void* sub_000000014045F2E0(void* a0) { return (void*)dbg_14045F2E0::sub_000000014045F2E0((void*)a0); }

static __forceinline void* sub_0000000140455C70(void* pArg1, void* pArg2)
{
    sub_000000014045F2E0(pArg2);
    return pArg1;
}

}
namespace dbg_140442E60 {
struct sub_0000000140442E60_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000140442E60_Base();
};

extern void* g_0000000145BEB258[];

struct sub_0000000140442E60_Object : sub_0000000140442E60_Base
{
    sub_0000000140442E60_Object();
};

__forceinline sub_0000000140442E60_Object::sub_0000000140442E60_Object()
{
    pVTable = g_0000000145BEB258;
}

}
namespace dbg_140455C00 {
struct Object_140337970;
struct Object_140337970
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
};

extern char g_0000000145BEDAE8[];
static __forceinline void sub_0000000140455C70(void* a0, void* a1) { dbg_140455C70::sub_0000000140455C70((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014045F2E0(void* a0) { return (void*)dbg_14045F2E0::sub_000000014045F2E0((void*)a0); }
static __forceinline void sub_0000000140442E60(void* a0) { new (Rel_Place(), (void*)a0) dbg_140442E60::sub_0000000140442E60_Object(); }

static __forceinline void* sub_0000000140455C00(Object_140337970* pArg1, void* pArg2)
{
    sub_0000000140442E60(pArg1);
    void* pLocal1 = &pArg1->n08;
    sub_0000000140455C70(pLocal1, sub_000000014045F2E0(pArg2));
    pArg1->p00 = g_0000000145BEDAE8;
    return pArg1;
}

}
namespace dbg_1404593E0 {
static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void sub_0000000140455C00(void* a0, void* a1) { dbg_140455C00::sub_0000000140455C00((dbg_140455C00::Object_140337970*)a0, (void*)a1); }
static __forceinline void* sub_000000014045F2E0(void* a0) { return (void*)dbg_14045F2E0::sub_000000014045F2E0((void*)a0); }

static __forceinline void sub_00000001404593E0(void* pArg1, void* pArg2)
{
    void* pLocal1 = sub_0000000140335550((void*)8, pArg1);
    void* pLocal2 = sub_000000014045F2E0(pArg2);
    sub_0000000140455C00(pLocal1, pLocal2);
}

}
namespace dbg_14045CEE0 {
struct Object_140350370;
struct Object_140350370_1;
struct Object_140350370
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    unsigned char n10;                  // 0x10
    char _unk0x11[0x7];
};
struct Object_140350370_1
{
    long long _unk0x00[3];
};

static __forceinline void* sub_000000014045CEE0(void* pArg1)
{
    Object_140350370 tLocal1;
    tLocal1.p00 = (void*)8;
    tLocal1.p08 = (void*)8;
    tLocal1.n10 = 1;
    *(Object_140350370_1*)pArg1 = *(Object_140350370_1*)(&tLocal1);
    return pArg1;
}

}
namespace dbg_14045F570 {
static __forceinline void* sub_000000014045F570(void* pValue)
{
    return pValue;
}

}
namespace dbg_1404603B0 {
static __forceinline void* sub_00000001404603B0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1404617F0 {
struct Object_140355080;
struct Object_140355080_1;
struct Object_140355080_2;
struct Object_140355080_1
{
    char _unk0x00[0x8];
};
struct Object_140355080_2
{
    Object_140355080_1 t00;                 // 0x00
};
struct Object_140355080
{
    Object_140355080_1 t00;                 // 0x00
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_00000001404603B0(void* a0) { return (void*)dbg_1404603B0::sub_00000001404603B0((void*)a0); }

static __forceinline void* sub_00000001404617F0(Object_140355080* pArg1, void* pArg2)
{
    pArg1->t00 = ((Object_140355080_2*)sub_00000001404603B0(pArg2))->t00;
    pArg1->n08 = 1;
    return pArg1;
}

}
namespace dbg_14045FDE0 {
static __forceinline void* sub_000000014045F570(void* a0) { return (void*)dbg_14045F570::sub_000000014045F570((void*)a0); }
static __forceinline void* sub_00000001404617F0(void* a0, void* a1) { return (void*)dbg_1404617F0::sub_00000001404617F0((dbg_1404617F0::Object_140355080*)a0, (void*)a1); }

static __forceinline void* sub_000000014045FDE0(void* pArg1, void* pArg2)
{
    sub_00000001404617F0(pArg1, sub_000000014045F570(pArg2));
    return pArg1;
}

}
namespace dbg_140460D30 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_0000000140460D30(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_14044D490 {
typedef void (*Fn_1414CBC90)(void*, void*);
struct Object_1414CBC90;
struct Object_1414CBC90
{
    char _unk0x00[0x20];
    Fn_1414CBC90 p20;                       // 0x20
};
struct IAllocator_415AEB00
{
    Object_1414CBC90* pVtbl;                // 0x00
};

void* sub_000000014044E490(void*);
bool sub_000000014044E620(void*);
void sub_000000014044F320(void*, void*);
class bc
{
public:
    static IAllocator_415AEB00* AllocatorInstance();   // 0x0000000140B3AC60
};

static __forceinline void sub_000000014044D490(void* pArg1)
{
    if (sub_000000014044E620(pArg1))
    {
        IAllocator_415AEB00* pLocal1 = bc::AllocatorInstance();
        Fn_1414CBC90 pLocal2 = pLocal1->pVtbl->p20;
        void* pLocal3 = sub_000000014044E490(pArg1);
        pLocal2(pLocal1, pLocal3);
    }
    sub_000000014044F320(pArg1, nullptr);
}

}
namespace dbg_140463A10 {
struct sub_0000000140463A10_Object
{
    void* pValue;                                    // +0x00
};

static __forceinline void sub_000000014044D490(void* a0) { dbg_14044D490::sub_000000014044D490((void*)a0); }

static __forceinline void sub_0000000140463A10(sub_0000000140463A10_Object* pObject)
{
    sub_000000014044D490(pObject->pValue);
}

}
namespace dbg_1404626C0 {
struct Object_140356580;
struct Object_140356580
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_0000000140463A10(void* a0) { dbg_140463A10::sub_0000000140463A10((dbg_140463A10::sub_0000000140463A10_Object*)a0); }

static __forceinline void sub_00000001404626C0(Object_140356580* pArg1)
{
    if (pArg1->n08 != 0)
        sub_0000000140463A10(&pArg1->n00);
}

}
namespace dbg_14044A060 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct IAllocator_415AEB00;
struct Interface_1414CB5E0
{
    virtual void vf0();
    virtual void* vf1(void*, int);
};

void sub_000000014044F320(void*, void*);
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void* sub_000000014044A060(void* pArg1, void* pArg2, unsigned long long nArg3, unsigned char nArg4)
{
    BC_ASSERT_TEXT(nArg3 <= 16, "align <= BC_DEFAULT_ALLOC_ALIGNMENT");
    void* pLocal2;
    if (nArg4 && pArg2 <= (void*)40 && nArg3 <= 8)
    {
        pLocal2 = pArg1;
    }
    else
    {
        void* pLocal3 = bc::sub_0000000140B3AC60();
        pLocal2 = ((Interface_1414CB5E0*)pLocal3)->vf1(pArg2, 16);
    }
    void* pLocal1 = pLocal2;
    if (pLocal1 != pArg1)
    {
        sub_000000014044F320(pArg1, pLocal1);
    }
    return pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140466AF0 {
struct Object_1414CBC40;
struct Object_1414CBC40
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_0000000140466AF0(Object_1414CBC40* pArg1)
{
    pArg1->n08 = 0;
}

}
namespace dbg_14044F160 {
static __forceinline void* sub_000000014044F160(void* pValue)
{
    return pValue;
}

}
namespace dbg_140459440 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14034DD50;
struct Object_14034DD50_1;
struct Object_14034DD50_2;
struct Object_14034DD50_3;
struct Object_14034DD50_3
{
    void* _unk0x00[2];
};
struct Object_14034DD50_2
{
    void* _unk0x00[1];
};
struct Object_14034DD50_1
{
    void* _unk0x00[3];
};
struct Object_14034DD50
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    unsigned char n10;                      // 0x10
    char _unk0x11[0x7];
};

static __forceinline void* sub_000000014045F2E0(void* a0) { return (void*)dbg_14045F2E0::sub_000000014045F2E0((void*)a0); }
static __forceinline void* sub_00000001404593E0(void* a0, void* a1) { dbg_1404593E0::sub_00000001404593E0((void*)a0, (void*)a1); return (void*)0; }
static __forceinline void* sub_000000014045CEE0(void* a0) { return (void*)dbg_14045CEE0::sub_000000014045CEE0((void*)a0); }
static __forceinline void* sub_000000014045FDE0(void* a0, void* a1) { return (void*)dbg_14045FDE0::sub_000000014045FDE0((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140460D30(void* a0, void* a1) { return (void*)dbg_140460D30::sub_0000000140460D30((dbg_140460D30::D2Record140B65730Strc*)a0, (void*)a1); }
static __forceinline void sub_00000001404626C0(void* a0) { dbg_1404626C0::sub_00000001404626C0((dbg_1404626C0::Object_140356580*)a0); }
static __forceinline void* sub_000000014044A060(void* a0, void* a1, void* a2, unsigned char a3) { return (void*)dbg_14044A060::sub_000000014044A060((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2, (unsigned char)a3); }
static __forceinline void sub_0000000140466AF0(void* a0) { dbg_140466AF0::sub_0000000140466AF0((dbg_140466AF0::Object_1414CBC40*)a0); }

static __forceinline void* sub_000000014044F160(void* a0) { return (void*)dbg_14044F160::sub_000000014044F160((void*)a0); }

static __forceinline void* sub_0000000140459440(void* pArg1, void* pArg2)
{
    BC_ASSERT_TEXT(!sub_000000014044E590(pArg1), "Impl() == nullptr");
    Object_14034DD50 tLocal1;
    Object_14034DD50_1 tLocal2;
    tLocal1 = *(Object_14034DD50*)sub_000000014045CEE0(&tLocal2);
    void* pLocal3 = sub_000000014044A060(pArg1, tLocal1.p00, tLocal1.p08, tLocal1.n10);
    Object_14034DD50_2 tLocal4;
    Object_14034DD50_3 tLocal5;
    sub_000000014045FDE0(&tLocal5, sub_0000000140460D30(&tLocal4, pArg1));
    sub_00000001404593E0(pLocal3, sub_000000014045F2E0(pArg2));
    sub_0000000140466AF0(&tLocal5);
    void* pLocal6 = sub_000000014044F160(pArg1);
    sub_00000001404626C0(&tLocal5);
    return pLocal6;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14044CC70 {
struct Object_1414CBC00;
struct Object_1414CBC00
{
    virtual void Slot0(int);
};

static __forceinline void sub_000000014044CC70(Object_1414CBC00* pArg1)
{
    pArg1->Slot0(0);
}

}
namespace dbg_14044E590 {
struct UNIT;

UNIT* sub_000000014044E490(UNIT* pUnit);

static __forceinline UNIT* sub_000000014044E590(UNIT* pUnit)
{
    return sub_000000014044E490(pUnit);
}

}
namespace dbg_14044B6F0 {
struct Object_1414CBC00;

static __forceinline void sub_000000014044CC70(Object_1414CBC00* a0) { dbg_14044CC70::sub_000000014044CC70((dbg_14044CC70::Object_1414CBC00*)a0); }
static __forceinline void sub_000000014044D490(void* a0) { dbg_14044D490::sub_000000014044D490((void*)a0); }
static __forceinline void* sub_000000014044E590(void* a0) { return (void*)dbg_14044E590::sub_000000014044E590((dbg_14044E590::UNIT*)a0); }

static __forceinline void sub_000000014044B6F0(void* pArg1)
{
    void* pLocal1 = sub_000000014044E590(pArg1);
    if (pLocal1)
    {
        sub_000000014044CC70((Object_1414CBC00*)pLocal1);
        sub_000000014044D490(pArg1);
    }
}

}
namespace dbg_140457F60 {
static __forceinline void sub_0000000140459440(void* a0, void* a1) { dbg_140459440::sub_0000000140459440((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014045F2E0(void* a0) { return (void*)dbg_14045F2E0::sub_000000014045F2E0((void*)a0); }
static __forceinline void sub_000000014044B6F0(void* a0) { dbg_14044B6F0::sub_000000014044B6F0((void*)a0); }

static __forceinline void sub_0000000140457F60(void* pArg1, void* pArg2)
{
    sub_000000014044B6F0(pArg1);
    sub_0000000140459440(pArg1, sub_000000014045F2E0(pArg2));
}

}
namespace dbg_140460530 {
static __forceinline void* sub_0000000140460530(void* pValue)
{
    return pValue;
}

}
namespace dbg_140442F10 {
struct TaggedPointer_1403394C0
{
    unsigned long long aValue[1];           // 0x00

    TaggedPointer_1403394C0();
    void Set(void* p);
};

__forceinline TaggedPointer_1403394C0::TaggedPointer_1403394C0()
{
    Set(nullptr);
}

}
namespace dbg_140443070 {
static __forceinline void sub_0000000140442F10(void* a0) { new (Rel_Place(), (void*)a0) dbg_140442F10::TaggedPointer_1403394C0(); }

static __forceinline void* sub_0000000140443070(void* pThis)
{
    sub_0000000140442F10(pThis);
    return pThis;
}

}
namespace dbg_140455CA0 {
struct Object_14034BFD0;
struct Object_14034BFD0
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_0000000140453380(void* a0) { return dbg_140453380::sub_0000000140453380((void*)a0); }
static __forceinline void sub_0000000140457F60(void* a0, void* a1) { dbg_140457F60::sub_0000000140457F60((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140460530(void* a0) { return (void*)dbg_140460530::sub_0000000140460530((void*)a0); }
static __forceinline void sub_0000000140443070(void* a0) { dbg_140443070::sub_0000000140443070((void*)a0); }

static __forceinline void* sub_0000000140455CA0(Object_14034BFD0* pArg1, unsigned char nArg2)
{
    sub_0000000140443070(&pArg1->n00);
    if (!sub_0000000140453380(&nArg2))
    {
        sub_0000000140457F60(&pArg1->n00, sub_0000000140460530(&nArg2));
    }
    return pArg1;
}

}
namespace dbg_140335370 {
static __forceinline void* sub_0000000140335370(void* pValue)
{
    return pValue;
}

}
namespace dbg_140336310 {
static __forceinline void* sub_0000000140336310(char* pArg1)
{
    return *pArg1 ? (void*)strlen(pArg1) : nullptr;
}

}
namespace dbg_140335350 {
static __forceinline void* sub_0000000140335350(void* pArg1, void* pArg2)
{
    return pArg1;
}

}
namespace dbg_140335D30 {
struct Object_140335D30;
struct Object_140335D30
{
    unsigned char* p00;                     // 0x00
    void* p08;                              // 0x08
    long long n10;                          // 0x10
    unsigned char n18;                      // 0x18
};

static __forceinline void sub_0000000140335D30(Object_140335D30* pArg1)
{
    pArg1->p08 = nullptr;
    pArg1->p00 = &pArg1->n18;
    pArg1->n10 = pArg1->n10 & 0x8000000000000000 | 0xF;
    pArg1->n10 |= (long long)0x8000000000000000;
    pArg1->p00[0] = 0;
}

}
namespace dbg_140336000 {
struct Object_140336000;
struct Object_140336000
{
    unsigned char* p00;                     // 0x00
    void* p08;                              // 0x08
};

static __forceinline void sub_0000000140336000(Object_140336000* pArg1, void* pArg2)
{
    pArg1->p00[(long long)pArg2] = 0;
    pArg1->p08 = pArg2;
}

}
namespace dbg_140336210 {
extern "C" void* memcpy(void*, const void*, unsigned long long);

static __forceinline void* sub_0000000140336210(void* pArg1, void* pArg2, unsigned long long nArg3)
{
    return nArg3 ? memcpy(pArg1, pArg2, nArg3) : pArg1;
}

}
namespace dbg_140336120 {
struct IAllocator_415AEB00;
struct Interface_140336120
{
    virtual void vf0();
    virtual void vf1(void*, int);
};

namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void sub_0000000140336120(void* pArg1, void* pArg2)
{
    void* pLocal1 = bc::sub_0000000140B3AC60();
    ((Interface_140336120*)pLocal1)->vf1(pArg2, 16);
}

}
namespace dbg_140335AD0 {
struct Object_140335AD0;
struct Bits64_0_63 { unsigned long long b : 63; };
struct Object_140335AD0
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};

static __forceinline void sub_0000000140336120(void* a0, void* a1) { dbg_140336120::sub_0000000140336120((void*)a0, (void*)a1); }

static __forceinline void sub_0000000140335AD0(Object_140335AD0* pArg1, unsigned long long nArg2)
{
    unsigned long long nLocal1 = ((long long)pArg1->p10 & 0x7FFFFFFFFFFFFFFFLL) + (unsigned long long)((long long)pArg1->p10 & 0x7FFFFFFFFFFFFFFFLL) / 2;
    if (nLocal1 < nArg2)
    {
        nLocal1 = nArg2;
    }
    ((Bits64_0_63*)&pArg1->p10)->b = nLocal1;
    sub_0000000140336120(pArg1, (void*)(nLocal1 + 1));
}

}
namespace dbg_140335FB0 {
struct Object_140335F60;
struct Object_140335F60
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    long long n10;                          // 0x10
};

static __forceinline void sub_0000000140335FB0(Object_140335F60* pArg1, void* pArg2)
{
    pArg1->p00 = pArg2;
    pArg1->n10 &= 0x7FFFFFFFFFFFFFFF;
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

void sub_0000000140336270(void*, void*);

static __forceinline void sub_00000001403359D0(Object_1403359D0* pArg1)
{
    if (!(pArg1->n10 >> 63 & 1))
        sub_0000000140336270(pArg1, pArg1->p00);
}

}
namespace dbg_140336040 {
struct Object_1403359D0;
struct Object_140336040;
struct Object_140336040_1;
struct Object_140336040
{
    void* p00;                          // 0x00
    Object_140336040_1* p08;            // 0x08
};
struct Object_140336040_1
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};

static __forceinline void sub_00000001403359D0(Object_1403359D0* a0) { dbg_1403359D0::sub_00000001403359D0((dbg_1403359D0::Object_1403359D0*)a0); }
static __forceinline void* sub_0000000140336210(void* a0, void* a1, unsigned long long a2) { return (void*)dbg_140336210::sub_0000000140336210((void*)a0, (void*)a1, (unsigned long long)a2); }

static __forceinline void sub_0000000140336040(Object_140336040* pArg1, void* pArg2)
{
    sub_0000000140336210(pArg2, pArg1->p00, (unsigned long long)(&pArg1->p08->n01));
    sub_00000001403359D0((Object_1403359D0*)pArg1);
}

}
namespace dbg_140336510 {
#define BC_ASSERT_HAND(expr, captures, text, message, report, ...) (true)
#define BC_ASSERT_SAY(expr, captures, text, message, ...) (true)
#define BC_ASSERT(...) ((void)0)
#define D2_CAPTURES(...) __VA_ARGS__

struct Object_140335AD0;
struct Object_140336040;
struct Object_140336510;
struct Object_140336510
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};

static __forceinline void* sub_0000000140335AD0(Object_140335AD0* a0, unsigned long long a1) { dbg_140335AD0::sub_0000000140335AD0((dbg_140335AD0::Object_140335AD0*)a0, (unsigned long long)a1); return (void*)0; }
static __forceinline void sub_0000000140335FB0(void* a0, void* a1) { dbg_140335FB0::sub_0000000140335FB0((dbg_140335FB0::Object_140335F60*)a0, (void*)a1); }
static __forceinline void sub_0000000140336040(Object_140336040* a0, void* a1) { dbg_140336040::sub_0000000140336040((dbg_140336040::Object_140336040*)a0, (void*)a1); }

struct D2AssertSite;

static __forceinline void sub_0000000140336510(Object_140336510* pArg1, unsigned long long nArg2)
{
    void* pLocal1;
    BC_ASSERT_SAY((void*)nArg2 <= sub_0000000140336360(pArg1), (&c0 = *(char*)(&nArg2), &c1 = *(char*)pArg1), "res_arg <= max_size()", "res_arg", void* pLocal1 = sub_0000000140336360((&c1)); return sub_0000000140334FE0((D2AssertSite*)&site, *(void*const*)(&c0), *(void*const*)(&pLocal1)););
    if (nArg2 > (unsigned long long)((long long)pArg1->p10 & 0x7FFFFFFFFFFFFFFFLL))
    {
        pLocal1 = sub_0000000140335AD0((Object_140335AD0*)pArg1, nArg2);
        sub_0000000140336040((Object_140336040*)pArg1, pLocal1);
        sub_0000000140335FB0(pArg1, pLocal1);
    }
}
#undef BC_ASSERT_HAND
#undef BC_ASSERT_SAY
#undef BC_ASSERT
#undef D2_CAPTURES
}
namespace dbg_140335CC0 {
struct Object_140336000;
struct Object_140335CC0;
struct Object_140335CC0
{
    void* p00;                          // 0x00
};

static __forceinline void sub_0000000140335D30(void* a0) { dbg_140335D30::sub_0000000140335D30((dbg_140335D30::Object_140335D30*)a0); }
static __forceinline void sub_0000000140336000(Object_140336000* a0, void* a1) { dbg_140336000::sub_0000000140336000((dbg_140336000::Object_140336000*)a0, (void*)a1); }
static __forceinline void* sub_0000000140336210(void* a0, void* a1, void* a2) { return (void*)dbg_140336210::sub_0000000140336210((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }
static __forceinline void sub_0000000140336510(void* a0, void* a1) { dbg_140336510::sub_0000000140336510((dbg_140336510::Object_140336510*)a0, (unsigned long long)(unsigned long long)a1); }

static __forceinline void sub_0000000140335CC0(Object_140335CC0* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140335D30(pArg1);
    sub_0000000140336510(pArg1, pArg3);
    sub_0000000140336210(pArg1->p00, pArg2, pArg3);
    sub_0000000140336000((Object_140336000*)pArg1, pArg3);
}

}
namespace dbg_1403353E0 {
static __forceinline void* sub_0000000140336310(void* a0) { return (void*)dbg_140336310::sub_0000000140336310((char*)a0); }
static __forceinline void* sub_0000000140335350(void* a0, void* a1) { return (void*)dbg_140335350::sub_0000000140335350((void*)a0, (void*)a1); }
static __forceinline void sub_0000000140335CC0(void* a0, void* a1, void* a2) { dbg_140335CC0::sub_0000000140335CC0((dbg_140335CC0::Object_140335CC0*)a0, (void*)a1, (void*)a2); }

static __forceinline void* sub_00000001403353E0(void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140335350(pArg1, pArg3);
    void* pLocal1 = sub_0000000140336310(pArg2);
    sub_0000000140335CC0(pArg1, pArg2, pLocal1);
    return pArg1;
}

}
namespace dbg_140391120 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void sub_0000000140391120(long long* pArg1, long long nArg2)
{
    BC_ASSERT_TEXT(!(nArg2 & 1), "(uintptr_t(p) & 1) == 0");
    pArg1[0] = nArg2 | 1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140383D30 {
struct TaggedPointer_1403394C0
{
    unsigned long long aValue[1];           // 0x00

    TaggedPointer_1403394C0();
    __forceinline void Set(void* a0) { dbg_140391120::sub_0000000140391120((long long*)this, (long long)(unsigned long long)a0); }
};

__forceinline TaggedPointer_1403394C0::TaggedPointer_1403394C0()
{
    Set(nullptr);
}

}
namespace dbg_140384300 {
static __forceinline void sub_0000000140383D30(void* a0) { new (Rel_Place(), (void*)a0) dbg_140383D30::TaggedPointer_1403394C0(); }

static __forceinline void* sub_0000000140384300(void* pThis)
{
    sub_0000000140383D30(pThis);
    return pThis;
}

}
namespace dbg_140385050 {
struct Object_140384E70;
struct Object_140384E70
{
    unsigned char n00;                  // 0x00
};

static __forceinline void sub_0000000140384300(void* a0) { dbg_140384300::sub_0000000140384300((void*)a0); }
struct Zero_140384E70_0 { char a00[40]; };
struct Class_140384E70
{
    Class_140384E70();
    Zero_140384E70_0 m0;
};

__forceinline Class_140384E70::Class_140384E70()
    : m0()
{
    sub_0000000140384300(&((Object_140384E70*)this)->n00);
}

}
namespace dbg_14042E5F0 {
static __forceinline bool sub_000000014042E5F0(void* pArg1)
{
    return false;
}

}
namespace dbg_140440150 {
static __forceinline void* sub_0000000140440150(void* pValue)
{
    return pValue;
}

}
namespace dbg_140431DA0 {
struct Object_140337970;
struct Object_140337970
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
};

extern char g_0000000145BEB298[];
void sub_0000000140431E10(void*, void*);
static __forceinline void* sub_0000000140440150(void* a0) { return (void*)dbg_140440150::sub_0000000140440150((void*)a0); }
void sub_0000000140442E20(void*);

static __forceinline void* sub_0000000140431DA0(Object_140337970* pArg1, void* pArg2)
{
    sub_0000000140442E20(pArg1);
    void* pLocal1 = &pArg1->n08;
    sub_0000000140431E10(pLocal1, sub_0000000140440150(pArg2));
    pArg1->p00 = g_0000000145BEB298;
    return pArg1;
}

}
namespace dbg_140436CA0 {
static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void sub_0000000140431DA0(void* a0, void* a1) { dbg_140431DA0::sub_0000000140431DA0((dbg_140431DA0::Object_140337970*)a0, (void*)a1); }
static __forceinline void* sub_0000000140440150(void* a0) { return (void*)dbg_140440150::sub_0000000140440150((void*)a0); }

static __forceinline void sub_0000000140436CA0(void* pArg1, void* pArg2)
{
    void* pLocal1 = sub_0000000140335550((void*)8, pArg1);
    void* pLocal2 = sub_0000000140440150(pArg2);
    sub_0000000140431DA0(pLocal1, pLocal2);
}

}
namespace dbg_14043C8A0 {
struct Object_140350370;
struct Object_140350370_1;
struct Object_140350370
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    unsigned char n10;                  // 0x10
    char _unk0x11[0x7];
};
struct Object_140350370_1
{
    long long _unk0x00[3];
};

static __forceinline void* sub_000000014043C8A0(void* pArg1)
{
    Object_140350370 tLocal1;
    tLocal1.p00 = (void*)8;
    tLocal1.p08 = (void*)8;
    tLocal1.n10 = 1;
    *(Object_140350370_1*)pArg1 = *(Object_140350370_1*)(&tLocal1);
    return pArg1;
}

}
namespace dbg_140440120 {
static __forceinline void* sub_0000000140440120(void* pValue)
{
    return pValue;
}

}
namespace dbg_1404431C0 {
struct Object_140355080;
struct Object_140355080_1;
struct Object_140355080_2;
struct Object_140355080_1
{
    char _unk0x00[0x8];
};
struct Object_140355080_2
{
    Object_140355080_1 t00;                 // 0x00
};
struct Object_140355080
{
    Object_140355080_1 t00;                 // 0x00
    unsigned char n08;                      // 0x08
};

void* sub_0000000140441670(void*);

static __forceinline void* sub_00000001404431C0(Object_140355080* pArg1, void* pArg2)
{
    pArg1->t00 = ((Object_140355080_2*)sub_0000000140441670(pArg2))->t00;
    pArg1->n08 = 1;
    return pArg1;
}

}
namespace dbg_140440870 {
static __forceinline void* sub_0000000140440120(void* a0) { return (void*)dbg_140440120::sub_0000000140440120((void*)a0); }
static __forceinline void* sub_00000001404431C0(void* a0, void* a1) { return (void*)dbg_1404431C0::sub_00000001404431C0((dbg_1404431C0::Object_140355080*)a0, (void*)a1); }

static __forceinline void* sub_0000000140440870(void* pArg1, void* pArg2)
{
    sub_00000001404431C0(pArg1, sub_0000000140440120(pArg2));
    return pArg1;
}

}
namespace dbg_1404422B0 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_00000001404422B0(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_140446680 {
struct sub_0000000140446680_Object
{
    void* pValue;                                    // +0x00
};

void sub_000000014044D410(void* pValue);

static __forceinline void sub_0000000140446680(sub_0000000140446680_Object* pObject)
{
    sub_000000014044D410(pObject->pValue);
}

}
namespace dbg_140445400 {
struct Object_140356580;
struct Object_140356580
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_0000000140446680(void* a0) { dbg_140446680::sub_0000000140446680((dbg_140446680::sub_0000000140446680_Object*)a0); }

static __forceinline void sub_0000000140445400(Object_140356580* pArg1)
{
    if (pArg1->n08 != 0)
        sub_0000000140446680(&pArg1->n00);
}

}
namespace dbg_14044F2A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void sub_000000014044F2A0(long long* pArg1, long long nArg2)
{
    BC_ASSERT_TEXT(!(nArg2 & 1), "(uintptr_t(p) & 1) == 0");
    pArg1[0] = nArg2 | 1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140449F50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct IAllocator_415AEB00;
struct Interface_1414CB5E0
{
    virtual void vf0();
    virtual void* vf1(void*, int);
};

static __forceinline void sub_000000014044F2A0(void* a0, void* a1) { dbg_14044F2A0::sub_000000014044F2A0((long long*)a0, (long long)(unsigned long long)a1); }
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void* sub_0000000140449F50(void* pArg1, void* pArg2, unsigned long long nArg3, unsigned char nArg4)
{
    BC_ASSERT_TEXT(nArg3 <= 16, "align <= BC_DEFAULT_ALLOC_ALIGNMENT");
    void* pLocal2;
    if (nArg4 && pArg2 <= (void*)40 && nArg3 <= 8)
    {
        pLocal2 = pArg1;
    }
    else
    {
        void* pLocal3 = bc::sub_0000000140B3AC60();
        pLocal2 = ((Interface_1414CB5E0*)pLocal3)->vf1(pArg2, 16);
    }
    void* pLocal1 = pLocal2;
    if (pLocal1 != pArg1)
    {
        sub_000000014044F2A0(pArg1, pLocal1);
    }
    return pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14044CD50 {
struct Object_1414CBC40;
struct Object_1414CBC40
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_000000014044CD50(Object_1414CBC40* pArg1)
{
    pArg1->n08 = 0;
}

}
namespace dbg_14044F150 {
static __forceinline void* sub_000000014044F150(void* pValue)
{
    return pValue;
}

}
namespace dbg_140436D00 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14034DD50;
struct Object_14034DD50_1;
struct Object_14034DD50_2;
struct Object_14034DD50_3;
struct Object_14034DD50_3
{
    void* _unk0x00[2];
};
struct Object_14034DD50_2
{
    void* _unk0x00[1];
};
struct Object_14034DD50_1
{
    void* _unk0x00[3];
};
struct Object_14034DD50
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    unsigned char n10;                      // 0x10
    char _unk0x11[0x7];
};

static __forceinline void* sub_0000000140440150(void* a0) { return (void*)dbg_140440150::sub_0000000140440150((void*)a0); }
static __forceinline void* sub_0000000140436CA0(void* a0, void* a1) { dbg_140436CA0::sub_0000000140436CA0((void*)a0, (void*)a1); return (void*)0; }
static __forceinline void* sub_000000014043C8A0(void* a0) { return (void*)dbg_14043C8A0::sub_000000014043C8A0((void*)a0); }
static __forceinline void* sub_0000000140440870(void* a0, void* a1) { return (void*)dbg_140440870::sub_0000000140440870((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001404422B0(void* a0, void* a1) { return (void*)dbg_1404422B0::sub_00000001404422B0((dbg_1404422B0::D2Record140B65730Strc*)a0, (void*)a1); }
static __forceinline void sub_0000000140445400(void* a0) { dbg_140445400::sub_0000000140445400((dbg_140445400::Object_140356580*)a0); }
static __forceinline void* sub_0000000140449F50(void* a0, void* a1, void* a2, unsigned char a3) { return (void*)dbg_140449F50::sub_0000000140449F50((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2, (unsigned char)a3); }
static __forceinline void sub_000000014044CD50(void* a0) { dbg_14044CD50::sub_000000014044CD50((dbg_14044CD50::Object_1414CBC40*)a0); }

static __forceinline void* sub_000000014044F150(void* a0) { return (void*)dbg_14044F150::sub_000000014044F150((void*)a0); }

static __forceinline void* sub_0000000140436D00(void* pArg1, void* pArg2)
{
    BC_ASSERT_TEXT(!sub_000000014044E570(pArg1), "Impl() == nullptr");
    Object_14034DD50 tLocal1;
    Object_14034DD50_1 tLocal2;
    tLocal1 = *(Object_14034DD50*)sub_000000014043C8A0(&tLocal2);
    void* pLocal3 = sub_0000000140449F50(pArg1, tLocal1.p00, tLocal1.p08, tLocal1.n10);
    Object_14034DD50_2 tLocal4;
    Object_14034DD50_3 tLocal5;
    sub_0000000140440870(&tLocal5, sub_00000001404422B0(&tLocal4, pArg1));
    sub_0000000140436CA0(pLocal3, sub_0000000140440150(pArg2));
    sub_000000014044CD50(&tLocal5);
    void* pLocal6 = sub_000000014044F150(pArg1);
    sub_0000000140445400(&tLocal5);
    return pLocal6;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14044CC30 {
struct Object_1414CBC00;
struct Object_1414CBC00
{
    virtual void Slot0(int);
};

static __forceinline void sub_000000014044CC30(Object_1414CBC00* pArg1)
{
    pArg1->Slot0(0);
}

}
namespace dbg_14044E430 {
bool sub_000000014044E5D0(void*);

static __forceinline void* sub_000000014044E430(void* pArg1)
{
    return sub_000000014044E5D0(pArg1) ? (void*)(((long long*)pArg1)[0] & 0xFFFFFFFFFFFFFFFEULL) : pArg1;
}

}
namespace dbg_14044E570 {
struct UNIT;

static __forceinline UNIT* sub_000000014044E430(UNIT* a0) { return (UNIT*)dbg_14044E430::sub_000000014044E430((void*)a0); }

static __forceinline UNIT* sub_000000014044E570(UNIT* pUnit)
{
    return sub_000000014044E430(pUnit);
}

}
namespace dbg_14044B6A0 {
struct Object_1414CBC00;

static __forceinline void sub_000000014044CC30(Object_1414CBC00* a0) { dbg_14044CC30::sub_000000014044CC30((dbg_14044CC30::Object_1414CBC00*)a0); }
void sub_000000014044D410(void*);
static __forceinline void* sub_000000014044E570(void* a0) { return (void*)dbg_14044E570::sub_000000014044E570((dbg_14044E570::UNIT*)a0); }

static __forceinline void sub_000000014044B6A0(void* pArg1)
{
    void* pLocal1 = sub_000000014044E570(pArg1);
    if (pLocal1)
    {
        sub_000000014044CC30((Object_1414CBC00*)pLocal1);
        sub_000000014044D410(pArg1);
    }
}

}
namespace dbg_1404352D0 {
static __forceinline void sub_0000000140436D00(void* a0, void* a1) { dbg_140436D00::sub_0000000140436D00((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140440150(void* a0) { return (void*)dbg_140440150::sub_0000000140440150((void*)a0); }
static __forceinline void sub_000000014044B6A0(void* a0) { dbg_14044B6A0::sub_000000014044B6A0((void*)a0); }

static __forceinline void sub_00000001404352D0(void* pArg1, void* pArg2)
{
    sub_000000014044B6A0(pArg1);
    sub_0000000140436D00(pArg1, sub_0000000140440150(pArg2));
}

}
namespace dbg_140441EB0 {
static __forceinline void* sub_0000000140441EB0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140442EE0 {
struct TaggedPointer_1403394C0
{
    unsigned long long aValue[1];           // 0x00

    TaggedPointer_1403394C0();
    __forceinline void Set(void* a0) { dbg_14044F2A0::sub_000000014044F2A0((long long*)this, (long long)(unsigned long long)a0); }
};

__forceinline TaggedPointer_1403394C0::TaggedPointer_1403394C0()
{
    Set(nullptr);
}

}
namespace dbg_140443010 {
static __forceinline void sub_0000000140442EE0(void* a0) { new (Rel_Place(), (void*)a0) dbg_140442EE0::TaggedPointer_1403394C0(); }

static __forceinline void* sub_0000000140443010(void* pThis)
{
    sub_0000000140442EE0(pThis);
    return pThis;
}

}
namespace dbg_140431E40 {
struct Object_14034BFD0;
struct Object_14034BFD0
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_000000014042E5F0(void* a0) { return dbg_14042E5F0::sub_000000014042E5F0((void*)a0); }
static __forceinline void sub_00000001404352D0(void* a0, void* a1) { dbg_1404352D0::sub_00000001404352D0((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140441EB0(void* a0) { return (void*)dbg_140441EB0::sub_0000000140441EB0((void*)a0); }
static __forceinline void sub_0000000140443010(void* a0) { dbg_140443010::sub_0000000140443010((void*)a0); }

static __forceinline void* sub_0000000140431E40(Object_14034BFD0* pArg1, unsigned char nArg2)
{
    sub_0000000140443010(&pArg1->n00);
    if (!sub_000000014042E5F0(&nArg2))
    {
        sub_00000001404352D0(&pArg1->n00, sub_0000000140441EB0(&nArg2));
    }
    return pArg1;
}

}
namespace dbg_14042E600 {
static __forceinline bool sub_000000014042E600(void* pArg1)
{
    return false;
}

}
namespace dbg_1404402E0 {
static __forceinline void* sub_00000001404402E0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140435690 {
void sub_0000000140438200(void*, void*);
static __forceinline void* sub_00000001404402E0(void* a0) { return (void*)dbg_1404402E0::sub_00000001404402E0((void*)a0); }
static __forceinline void sub_000000014044B6A0(void* a0) { dbg_14044B6A0::sub_000000014044B6A0((void*)a0); }

static __forceinline void sub_0000000140435690(void* pArg1, void* pArg2)
{
    sub_000000014044B6A0(pArg1);
    sub_0000000140438200(pArg1, sub_00000001404402E0(pArg2));
}

}
namespace dbg_140441F70 {
static __forceinline void* sub_0000000140441F70(void* pValue)
{
    return pValue;
}

}
namespace dbg_140432A50 {
struct Object_14034BFD0;
struct Object_14034BFD0
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_000000014042E600(void* a0) { return dbg_14042E600::sub_000000014042E600((void*)a0); }
static __forceinline void sub_0000000140435690(void* a0, void* a1) { dbg_140435690::sub_0000000140435690((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140441F70(void* a0) { return (void*)dbg_140441F70::sub_0000000140441F70((void*)a0); }
static __forceinline void sub_0000000140443010(void* a0) { dbg_140443010::sub_0000000140443010((void*)a0); }

static __forceinline void* sub_0000000140432A50(Object_14034BFD0* pArg1, unsigned char nArg2)
{
    sub_0000000140443010(&pArg1->n00);
    if (!sub_000000014042E600(&nArg2))
    {
        sub_0000000140435690(&pArg1->n00, sub_0000000140441F70(&nArg2));
    }
    return pArg1;
}

}
namespace dbg_14042E610 {
static __forceinline bool sub_000000014042E610(void* pArg1)
{
    return false;
}

}
namespace dbg_140440320 {
static __forceinline void* sub_0000000140440320(void* pValue)
{
    return pValue;
}

}
namespace dbg_1404357D0 {
void sub_0000000140438900(void*, void*);
static __forceinline void* sub_0000000140440320(void* a0) { return (void*)dbg_140440320::sub_0000000140440320((void*)a0); }
static __forceinline void sub_000000014044B6A0(void* a0) { dbg_14044B6A0::sub_000000014044B6A0((void*)a0); }

static __forceinline void sub_00000001404357D0(void* pArg1, void* pArg2)
{
    sub_000000014044B6A0(pArg1);
    sub_0000000140438900(pArg1, sub_0000000140440320(pArg2));
}

}
namespace dbg_140441FB0 {
static __forceinline void* sub_0000000140441FB0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140432E50 {
struct Object_14034BFD0;
struct Object_14034BFD0
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_000000014042E610(void* a0) { return dbg_14042E610::sub_000000014042E610((void*)a0); }
static __forceinline void sub_00000001404357D0(void* a0, void* a1) { dbg_1404357D0::sub_00000001404357D0((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140441FB0(void* a0) { return (void*)dbg_140441FB0::sub_0000000140441FB0((void*)a0); }
static __forceinline void sub_0000000140443010(void* a0) { dbg_140443010::sub_0000000140443010((void*)a0); }

static __forceinline void* sub_0000000140432E50(Object_14034BFD0* pArg1, unsigned char nArg2)
{
    sub_0000000140443010(&pArg1->n00);
    if (!sub_000000014042E610(&nArg2))
    {
        sub_00000001404357D0(&pArg1->n00, sub_0000000140441FB0(&nArg2));
    }
    return pArg1;
}

}
namespace dbg_14042E620 {
static __forceinline bool sub_000000014042E620(void* pArg1)
{
    return false;
}

}
namespace dbg_140440710 {
static __forceinline void* sub_0000000140440710(void* pValue)
{
    return pValue;
}

}
namespace dbg_14044CCB0 {
struct Object_1414CBC00;
struct Object_1414CBC00
{
    virtual void Slot0(int);
};

static __forceinline void sub_000000014044CCB0(Object_1414CBC00* pArg1)
{
    pArg1->Slot0(0);
}

}
namespace dbg_14044E4F0 {
bool sub_000000014044E670(void*);

static __forceinline void* sub_000000014044E4F0(void* pArg1)
{
    return sub_000000014044E670(pArg1) ? (void*)(((long long*)pArg1)[0] & 0xFFFFFFFFFFFFFFFEULL) : pArg1;
}

}
namespace dbg_14044F3A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void sub_000000014044F3A0(long long* pArg1, long long nArg2)
{
    BC_ASSERT_TEXT(!(nArg2 & 1), "(uintptr_t(p) & 1) == 0");
    pArg1[0] = nArg2 | 1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14044D510 {
typedef void (*Fn_1414CBC90)(void*, void*);
struct Object_1414CBC90;
struct Object_1414CBC90
{
    char _unk0x00[0x20];
    Fn_1414CBC90 p20;                       // 0x20
};
struct IAllocator_415AEB00
{
    Object_1414CBC90* pVtbl;                // 0x00
};

static __forceinline void* sub_000000014044E4F0(void* a0) { return (void*)dbg_14044E4F0::sub_000000014044E4F0((void*)a0); }
bool sub_000000014044E670(void*);
static __forceinline void sub_000000014044F3A0(void* a0, void* a1) { dbg_14044F3A0::sub_000000014044F3A0((long long*)a0, (long long)(unsigned long long)a1); }
class bc
{
public:
    static IAllocator_415AEB00* AllocatorInstance();   // 0x0000000140B3AC60
};

static __forceinline void sub_000000014044D510(void* pArg1)
{
    if (sub_000000014044E670(pArg1))
    {
        IAllocator_415AEB00* pLocal1 = bc::AllocatorInstance();
        Fn_1414CBC90 pLocal2 = pLocal1->pVtbl->p20;
        void* pLocal3 = sub_000000014044E4F0(pArg1);
        pLocal2(pLocal1, pLocal3);
    }
    sub_000000014044F3A0(pArg1, nullptr);
}

}
namespace dbg_14044E5B0 {
struct UNIT;

static __forceinline UNIT* sub_000000014044E4F0(UNIT* a0) { return (UNIT*)dbg_14044E4F0::sub_000000014044E4F0((void*)a0); }

static __forceinline UNIT* sub_000000014044E5B0(UNIT* pUnit)
{
    return sub_000000014044E4F0(pUnit);
}

}
namespace dbg_14044B740 {
struct Object_1414CBC00;

static __forceinline void sub_000000014044CCB0(Object_1414CBC00* a0) { dbg_14044CCB0::sub_000000014044CCB0((dbg_14044CCB0::Object_1414CBC00*)a0); }
static __forceinline void sub_000000014044D510(void* a0) { dbg_14044D510::sub_000000014044D510((void*)a0); }
static __forceinline void* sub_000000014044E5B0(void* a0) { return (void*)dbg_14044E5B0::sub_000000014044E5B0((dbg_14044E5B0::UNIT*)a0); }

static __forceinline void sub_000000014044B740(void* pArg1)
{
    void* pLocal1 = sub_000000014044E5B0(pArg1);
    if (pLocal1)
    {
        sub_000000014044CCB0((Object_1414CBC00*)pLocal1);
        sub_000000014044D510(pArg1);
    }
}

}
namespace dbg_140436040 {
void sub_000000014043B840(void*, void*);
static __forceinline void* sub_0000000140440710(void* a0) { return (void*)dbg_140440710::sub_0000000140440710((void*)a0); }
static __forceinline void sub_000000014044B740(void* a0) { dbg_14044B740::sub_000000014044B740((void*)a0); }

static __forceinline void sub_0000000140436040(void* pArg1, void* pArg2)
{
    sub_000000014044B740(pArg1);
    sub_000000014043B840(pArg1, sub_0000000140440710(pArg2));
}

}
namespace dbg_140442160 {
static __forceinline void* sub_0000000140442160(void* pValue)
{
    return pValue;
}

}
namespace dbg_140442F40 {
struct TaggedPointer_1403394C0
{
    unsigned long long aValue[1];           // 0x00

    TaggedPointer_1403394C0();
    __forceinline void Set(void* a0) { dbg_14044F3A0::sub_000000014044F3A0((long long*)this, (long long)(unsigned long long)a0); }
};

__forceinline TaggedPointer_1403394C0::TaggedPointer_1403394C0()
{
    Set(nullptr);
}

}
namespace dbg_1404430A0 {
static __forceinline void sub_0000000140442F40(void* a0) { new (Rel_Place(), (void*)a0) dbg_140442F40::TaggedPointer_1403394C0(); }

static __forceinline void* sub_00000001404430A0(void* pThis)
{
    sub_0000000140442F40(pThis);
    return pThis;
}

}
namespace dbg_140434950 {
struct Object_14034BFD0;
struct Object_14034BFD0
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_000000014042E620(void* a0) { return dbg_14042E620::sub_000000014042E620((void*)a0); }
static __forceinline void sub_0000000140436040(void* a0, void* a1) { dbg_140436040::sub_0000000140436040((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140442160(void* a0) { return (void*)dbg_140442160::sub_0000000140442160((void*)a0); }
static __forceinline void sub_00000001404430A0(void* a0) { dbg_1404430A0::sub_00000001404430A0((void*)a0); }

static __forceinline void* sub_0000000140434950(Object_14034BFD0* pArg1, unsigned char nArg2)
{
    sub_00000001404430A0(&pArg1->n00);
    if (!sub_000000014042E620(&nArg2))
    {
        sub_0000000140436040(&pArg1->n00, sub_0000000140442160(&nArg2));
    }
    return pArg1;
}

}
namespace dbg_14042F4B0 {
void sub_000000014043C260(void*, void*);
static __forceinline void* sub_0000000140442F10(void* a0) { return (void*)new (Rel_Place(), (void*)a0) dbg_140442F10::TaggedPointer_1403394C0(); }

static __forceinline void* sub_000000014042F4B0(void* pArg1, void* pArg2)
{
    sub_0000000140442F10(pArg1);
    sub_000000014043C260(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_140443040 {
static __forceinline void* sub_000000014042F4B0(void* a0, void* a1) { return (void*)dbg_14042F4B0::sub_000000014042F4B0((void*)a0, (void*)a1); }

static __forceinline void* sub_0000000140443040(void* pArg1, void* pArg2)
{
    sub_000000014042F4B0(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_1404442A0 {
struct Object_140384EC0;
struct Object_140384EC0
{
    unsigned char n00;                      // 0x00
};

static __forceinline void* sub_0000000140443040(void* a0, void* a1) { return (void*)dbg_140443040::sub_0000000140443040((void*)a0, (void*)a1); }

static __forceinline void* sub_00000001404442A0(void* pArg1, Object_140384EC0* pArg2)
{
    void* pLocal1 = pArg1;
    sub_0000000140443040(pLocal1, &pArg2->n00);
    return pArg1;
}

}
namespace dbg_140444460 {
struct Object_14040D940;
struct Object_14040D940
{
    char _unk0x00[0x4];
    unsigned char n04;                      // 0x04
};

static __forceinline void* sub_0000000140444460(Object_14040D940* pArg1)
{
    pArg1->n04 = 0;
    return pArg1;
}

}
namespace dbg_140445270 {
struct UNIT;

static __forceinline UNIT* sub_000000014044B6F0(UNIT* a0) { dbg_14044B6F0::sub_000000014044B6F0((void*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140445270(UNIT* pUnit)
{
    return sub_000000014044B6F0(pUnit);
}

}
namespace dbg_140445300 {
struct UNIT;

static __forceinline UNIT* sub_0000000140445270(UNIT* a0) { return (UNIT*)dbg_140445270::sub_0000000140445270((dbg_140445270::UNIT*)a0); }

static __forceinline UNIT* sub_0000000140445300(UNIT* pUnit)
{
    return sub_0000000140445270(pUnit);
}

}
namespace dbg_1404461B0 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_140445300::sub_0000000140445300((dbg_140445300::UNIT*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_1404448D0 {
struct Object_1404448D0;
struct Object_1404448D0_1;
struct Object_1404448D0_2;
struct Object_1404448D0_3;
struct Object_1404448D0_4;
struct Object_1404448D0_4
{
    unsigned char n00;                      // 0x00
};
struct Object_1404448D0_3
{
    unsigned char n00;                      // 0x00
};
struct Object_1404448D0_2
{
    unsigned char n00;                      // 0x00
};
struct Object_1404448D0_1
{
    unsigned char n00;                      // 0x00
};
struct Object_1404448D0
{
    void* p00;                              // 0x00
    unsigned char n08;                      // 0x08
    char _unk0x09[0x3];
    int n0C;                                // 0x0C
    unsigned char n10;                      // 0x10
    char _unk0x11[0x1F];
    int n30;                                // 0x30
    unsigned char n34;                      // 0x34
    char _unk0x35[0x7];
    unsigned char n3C;                      // 0x3C
    char _unk0x3D[0xB];
    unsigned char n48;                      // 0x48
    char _unk0x49[0x27];
    unsigned char n70;                      // 0x70
    char _unk0x71[0x7];
    unsigned char n78;                      // 0x78
    char _unk0x79[0x27];
    unsigned char nA0;                      // 0xA0
    char _unk0xA1[0x27];
    unsigned char nC8;                      // 0xC8
    char _unk0xC9[0x27];
    unsigned char nF0;                      // 0xF0
    char _unk0xF1[0x27];
    unsigned char n118;                     // 0x118
    char _unk0x119[0x27];
    unsigned char n140;                     // 0x140
};

static __forceinline void* sub_0000000140335370(void* a0) { return (void*)dbg_140335370::sub_0000000140335370((void*)a0); }
static __forceinline void sub_00000001403353E0(void* a0, void const* a1, unsigned long long a2) { dbg_1403353E0::sub_00000001403353E0((void*)a0, (void*)a1, (void*)(unsigned long long)a2); }
static __forceinline void* sub_0000000140385050(void* a0) { return (void*)new (Rel_Place(), (void*)a0) dbg_140385050::Class_140384E70(); }
static __forceinline void* sub_0000000140431E40(void* a0, unsigned char a1) { return (void*)dbg_140431E40::sub_0000000140431E40((dbg_140431E40::Object_14034BFD0*)a0, (unsigned char)a1); }
static __forceinline void* sub_0000000140432A50(void* a0, unsigned char a1) { return (void*)dbg_140432A50::sub_0000000140432A50((dbg_140432A50::Object_14034BFD0*)a0, (unsigned char)a1); }
static __forceinline void* sub_0000000140432E50(void* a0, unsigned char a1) { return (void*)dbg_140432E50::sub_0000000140432E50((dbg_140432E50::Object_14034BFD0*)a0, (unsigned char)a1); }
static __forceinline void* sub_0000000140434950(void* a0, unsigned char a1) { return (void*)dbg_140434950::sub_0000000140434950((dbg_140434950::Object_14034BFD0*)a0, (unsigned char)a1); }
static __forceinline void* sub_00000001404442A0(void* a0, void* a1) { return (void*)dbg_1404442A0::sub_00000001404442A0((void*)a0, (dbg_1404442A0::Object_140384EC0*)a1); }
static __forceinline void* sub_0000000140444460(void* a0) { return (void*)dbg_140444460::sub_0000000140444460((dbg_140444460::Object_14040D940*)a0); }
static __forceinline void sub_00000001404461B0(void* a0) { ((dbg_1404461B0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }

static __forceinline void* sub_00000001404448D0(Object_1404448D0* pArg1, void* pArg2, void* pArg3)
{
    pArg1->p00 = (void*)"[<";
    pArg1->n08 = 0;
    pArg1->n0C = 0;
    __stosb((unsigned char*)(&pArg1->n10), 0, 32);
    pArg1->n30 = 0;
    sub_0000000140444460(&pArg1->n34);
    sub_0000000140444460(&pArg1->n3C);
    void* pLocal1 = &pArg1->n48;
    int nLocal2;
    sub_00000001403353E0(pLocal1, (void const*)pArg2, (unsigned long long)sub_0000000140335370(&nLocal2));
    pArg1->n70 = 0;
    void* pLocal3 = &pArg1->n78;
    sub_00000001404442A0(pLocal3, pArg3);
    sub_0000000140385050(&pArg1->nA0);
    Object_1404448D0_1 tLocal4 = {};
    void* pLocal5 = &pArg1->nC8;
    sub_0000000140431E40(pLocal5, tLocal4.n00);
    Object_1404448D0_2 tLocal6 = {};
    void* pLocal7 = &pArg1->nF0;
    sub_0000000140432A50(pLocal7, tLocal6.n00);
    Object_1404448D0_3 tLocal8 = {};
    void* pLocal9 = &pArg1->n118;
    sub_0000000140432E50(pLocal9, tLocal8.n00);
    Object_1404448D0_4 tLocal10 = {};
    void* pLocal11 = &pArg1->n140;
    sub_0000000140434950(pLocal11, tLocal10.n00);
    sub_00000001404461B0(pArg3);
    return pArg1;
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
namespace dbg_14038EAA0 {
struct Object_1414CBC00;
struct Object_1414CBC00
{
    virtual void Slot0(int);
};

static __forceinline void sub_000000014038EAA0(Object_1414CBC00* pArg1)
{
    pArg1->Slot0(0);
}

}
namespace dbg_14038F1E0 {
typedef void (*Fn_1414CBC90)(void*, void*);
struct Object_1414CBC90;
struct Object_1414CBC90
{
    char _unk0x00[0x20];
    Fn_1414CBC90 p20;                       // 0x20
};
struct IAllocator_415AEB00
{
    Object_1414CBC90* pVtbl;                // 0x00
};

void* sub_000000014038FE30(void*);
bool sub_00000001403906D0(void*);
static __forceinline void sub_0000000140391120(void* a0, void* a1) { dbg_140391120::sub_0000000140391120((long long*)a0, (long long)(unsigned long long)a1); }
class bc
{
public:
    static IAllocator_415AEB00* AllocatorInstance();   // 0x0000000140B3AC60
};

static __forceinline void sub_000000014038F1E0(void* pArg1)
{
    if (sub_00000001403906D0(pArg1))
    {
        IAllocator_415AEB00* pLocal1 = bc::AllocatorInstance();
        Fn_1414CBC90 pLocal2 = pLocal1->pVtbl->p20;
        void* pLocal3 = sub_000000014038FE30(pArg1);
        pLocal2(pLocal1, pLocal3);
    }
    sub_0000000140391120(pArg1, nullptr);
}

}
namespace dbg_140390030 {
struct UNIT;

UNIT* sub_000000014038FE30(UNIT* pUnit);

static __forceinline UNIT* sub_0000000140390030(UNIT* pUnit)
{
    return sub_000000014038FE30(pUnit);
}

}
namespace dbg_14038DF90 {
struct Object_1414CBC00;

static __forceinline void sub_000000014038EAA0(Object_1414CBC00* a0) { dbg_14038EAA0::sub_000000014038EAA0((dbg_14038EAA0::Object_1414CBC00*)a0); }
static __forceinline void sub_000000014038F1E0(void* a0) { dbg_14038F1E0::sub_000000014038F1E0((void*)a0); }
static __forceinline void* sub_0000000140390030(void* a0) { return (void*)dbg_140390030::sub_0000000140390030((dbg_140390030::UNIT*)a0); }

static __forceinline void sub_000000014038DF90(void* pArg1)
{
    void* pLocal1 = sub_0000000140390030(pArg1);
    if (pLocal1)
    {
        sub_000000014038EAA0((Object_1414CBC00*)pLocal1);
        sub_000000014038F1E0(pArg1);
    }
}

}
namespace dbg_1403861D0 {
struct UNIT;

static __forceinline UNIT* sub_000000014038DF90(UNIT* a0) { dbg_14038DF90::sub_000000014038DF90((void*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_00000001403861D0(UNIT* pUnit)
{
    return sub_000000014038DF90(pUnit);
}

}
namespace dbg_140386450 {
struct UNIT;

static __forceinline UNIT* sub_00000001403861D0(UNIT* a0) { return (UNIT*)dbg_1403861D0::sub_00000001403861D0((dbg_1403861D0::UNIT*)a0); }

static __forceinline UNIT* sub_0000000140386450(UNIT* pUnit)
{
    return sub_00000001403861D0(pUnit);
}

}
namespace dbg_140386DC0 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_140386450::sub_0000000140386450((dbg_140386450::UNIT*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_140445250 {
struct UNIT;

static __forceinline UNIT* sub_000000014044B6A0(UNIT* a0) { dbg_14044B6A0::sub_000000014044B6A0((void*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140445250(UNIT* pUnit)
{
    return sub_000000014044B6A0(pUnit);
}

}
namespace dbg_1404452E0 {
struct UNIT;

static __forceinline UNIT* sub_0000000140445250(UNIT* a0) { return (UNIT*)dbg_140445250::sub_0000000140445250((dbg_140445250::UNIT*)a0); }

static __forceinline UNIT* sub_00000001404452E0(UNIT* pUnit)
{
    return sub_0000000140445250(pUnit);
}

}
namespace dbg_140446180 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_1404452E0::sub_00000001404452E0((dbg_1404452E0::UNIT*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_140445290 {
struct UNIT;

static __forceinline UNIT* sub_000000014044B740(UNIT* a0) { dbg_14044B740::sub_000000014044B740((void*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140445290(UNIT* pUnit)
{
    return sub_000000014044B740(pUnit);
}

}
namespace dbg_140445320 {
struct UNIT;

static __forceinline UNIT* sub_0000000140445290(UNIT* a0) { return (UNIT*)dbg_140445290::sub_0000000140445290((dbg_140445290::UNIT*)a0); }

static __forceinline UNIT* sub_0000000140445320(UNIT* pUnit)
{
    return sub_0000000140445290(pUnit);
}

}
namespace dbg_1404461E0 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_140445320::sub_0000000140445320((dbg_140445320::UNIT*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_140450F60 {
struct Object_1403999F0;
struct Object_1403999F0
{
    char _unk0x00[0x4];
    unsigned char n04;                      // 0x04
};

static __forceinline void sub_0000000140450F60(Object_1403999F0* pArg1)
{
    if (pArg1->n04 != 0 && 0 != 0)
    pArg1->n04 = 0;
}

}
namespace dbg_140446210 {
struct UNIT;

static __forceinline UNIT* sub_0000000140450F60(UNIT* a0) { dbg_140450F60::sub_0000000140450F60((dbg_140450F60::Object_1403999F0*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140446210(UNIT* pUnit)
{
    return sub_0000000140450F60(pUnit);
}

}
namespace dbg_1404462C0 {
struct Buffer;
struct Object_1404462C0;
struct Object_1404462C0
{
    char _unk0x00[0x34];
    unsigned char n34;                      // 0x34
    char _unk0x35[0x7];
    unsigned char n3C;                      // 0x3C
    char _unk0x3D[0xB];
    unsigned char n48;                      // 0x48
    char _unk0x49[0x2F];
    unsigned char n78;                      // 0x78
    char _unk0x79[0x27];
    unsigned char nA0;                      // 0xA0
    char _unk0xA1[0x27];
    unsigned char nC8;                      // 0xC8
    char _unk0xC9[0x27];
    unsigned char nF0;                      // 0xF0
    char _unk0xF1[0x27];
    unsigned char n118;                     // 0x118
    char _unk0x119[0x27];
    unsigned char n140;                     // 0x140
};

static __forceinline void FreeBuffer(Buffer& a0) { dbg_140335510::sub_0000000140335510((dbg_140335510::UNIT*)&a0); }
static __forceinline void sub_0000000140386DC0(void* a0) { ((dbg_140386DC0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
static __forceinline void sub_0000000140446180(void* a0) { ((dbg_140446180::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
static __forceinline void sub_00000001404461B0(void* a0) { ((dbg_1404461B0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
static __forceinline void sub_00000001404461E0(void* a0) { ((dbg_1404461E0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
static __forceinline void sub_0000000140446210(void* a0) { dbg_140446210::sub_0000000140446210((dbg_140446210::UNIT*)a0); }

static __forceinline void sub_00000001404462C0(Object_1404462C0* pArg1)
{
    sub_00000001404461E0(&pArg1->n140);
    sub_0000000140446180(&pArg1->n118);
    sub_0000000140446180(&pArg1->nF0);
    sub_0000000140446180(&pArg1->nC8);
    sub_0000000140386DC0(&pArg1->nA0);
    sub_00000001404461B0(&pArg1->n78);
    FreeBuffer(*(Buffer*)(&pArg1->n48));
    sub_0000000140446210(&pArg1->n3C);
    sub_0000000140446210(&pArg1->n34);
}

}
namespace dbg_142A47C40 {
#define BC_ASSERT(...) ((void)0)
struct Object_142A47C40;
struct Object_142A47C40
{
    void sub_0000000142A47C40(int nArg2);
    char _unk0x00[0x8];
    unsigned char m_isString;               // 0x08
    char _unk0x09[0x27];
    int n30;                                // 0x30
};

__forceinline void Object_142A47C40::sub_0000000142A47C40(int nArg2)
{
    D2_ASSERT(!m_isString);
    this->n30 = nArg2;
}
#undef BC_ASSERT
}
namespace dbg_140452060 {
struct Object_1404448D0;
struct Object_140455CA0;
struct Empty {};
struct Object_140455CA0
{
    __forceinline Object_140455CA0(Empty a0) { dbg_140455CA0::sub_0000000140455CA0((dbg_140455CA0::Object_14034BFD0*)this, *(unsigned char*)&a0); }
    Object_140455CA0(const Object_140455CA0&);
    void* _unk0x00[6];
};

struct Static_1404448D0
{
    __forceinline Static_1404448D0(void* a0, Object_140455CA0 a1) { dbg_1404448D0::sub_00000001404448D0((dbg_1404448D0::Object_1404448D0*)this, (void*)a0, (void*)&a1); }
    __forceinline ~Static_1404448D0() { dbg_1404462C0::sub_00000001404462C0((dbg_1404462C0::Object_1404462C0*)this); }
    void* _unk0x00[1];
};
struct Object_142A47C40
{
    __forceinline void sub_0000000142A47C40(int a0) { ((dbg_142A47C40::Object_142A47C40*)this)->sub_0000000142A47C40(a0); }
    void* _unk0x00[1];
};

static __forceinline void* sub_0000000140452060()
{
    static Static_1404448D0 s_t149D44C40((void*)"Controller Weapon Swap Separate Bindings", Object_140455CA0(Empty{}));
    ((Object_142A47C40*)(&s_t149D44C40))->sub_0000000142A47C40(0);
    return &s_t149D44C40;
}

}
namespace dbg_14158F860 {
#define BC_ASSERT(...) ((void)0)
struct SChannelSsl;

extern SChannelSsl* g_000000014AAE1FD0;

static __forceinline SChannelSsl* sub_000000014158F860()
{
    BC_ASSERT(g_000000014AAE1FD0);
    return g_000000014AAE1FD0;
}
#undef BC_ASSERT
}
namespace dbg_140352C80 {
static __forceinline void* sub_0000000140352C80(void* pValue)
{
    return pValue;
}

}
namespace dbg_142A4ACB0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
typedef void (*Fn_1406F9770)(void*, void*);
struct Object_1406F9770;
struct Object_1406F9770_1;
struct Object_1406F9770_1
{
    char _unk0x00[0x8];
    Fn_1406F9770 p08;                       // 0x08
};
struct Object_1406F9770
{
    unsigned char n00;                      // 0x00
};

static __forceinline void* sub_0000000140352C80(void* a0) { return (void*)dbg_140352C80::sub_0000000140352C80((void*)a0); }
static __forceinline void* sub_000000014044E570(void* a0) { return (void*)dbg_14044E570::sub_000000014044E570((dbg_14044E570::UNIT*)a0); }

static __forceinline void sub_0000000142A4ACB0(Object_1406F9770* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(sub_000000014044E570(&pArg1->n00), "m_func.Impl()");
    Object_1406F9770_1** pLocal1 = (Object_1406F9770_1**)sub_000000014044E570(&pArg1->n00);
    Fn_1406F9770 pLocal2 = (*pLocal1)->p08;
    void* pLocal3 = sub_0000000140352C80(&nArg2);
    pLocal2(pLocal1, pLocal3);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_142A47E70 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_142A47E70;
struct Object_142A47E70
{
    char _unk0x00[0x8];
    unsigned char n08;                  // 0x08
    char _unk0x09[0x3];
    int n0C;                            // 0x0C
    char _unk0x10[0xB8];
    unsigned char nC8;                  // 0xC8
    char _unk0xC9[0x4F];
    unsigned char n118;                 // 0x118
};

static __forceinline int sub_0000000142A4ACB0(void* a0, int a1) { dbg_142A4ACB0::sub_0000000142A4ACB0((dbg_142A4ACB0::Object_1406F9770*)a0, a1); return (int)0; }

static __forceinline int sub_0000000142A47E70(Object_142A47E70* pArg1)
{
    BC_ASSERT_TEXT(!pArg1->n08, "!m_isString");
    void* pLocal1 = &pArg1->n118;
    void* pLocal2 = &pArg1->nC8;
    return sub_0000000142A4ACB0(pLocal1, sub_0000000142A4ACB0(pLocal2, pArg1->n0C));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1404D26D0 {
struct Unk_14010F420_UI;

static __forceinline bool sub_000000014036B040() { return dbg_14036B040::sub_000000014036B040(); }
static __forceinline bool sub_000000014040C970(void* a0, void* a1) { return dbg_14040C970::sub_000000014040C970((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140452060() { return (void*)dbg_140452060::sub_0000000140452060(); }
class UISystem
{
public:
    static __forceinline Unk_14010F420_UI* GetPropertyStore() { return (Unk_14010F420_UI*)dbg_14158F860::sub_000000014158F860(); }
};
static __forceinline int sub_0000000142A47E70(void* a0) { return dbg_142A47E70::sub_0000000142A47E70((dbg_142A47E70::Object_142A47E70*)a0); }

static __forceinline int sub_00000001404D26D0()
{
    unsigned char nLocal1 = sub_0000000142A47E70(sub_0000000140452060()) ? true : false;
    Unk_14010F420_UI* pLocal2;
    int nLocal3 = !sub_000000014036B040() && (pLocal2 = UISystem::GetPropertyStore(), sub_000000014040C970(pLocal2, (void*)-948060985116032494LL)) && nLocal1 ? 16 : 0;
    return nLocal3;
}

}
namespace dbg_1404D1830 {
struct Pos_140A6A010
{
    __forceinline Pos_140A6A010() { dbg_140A6A010::sub_0000000140A6A010((dbg_140A6A010::Object_140A6A010*)this); }
    int a;
    int b;
    int c;
    int d;
};
struct Slot_1404D1830
{
    int n00;
    int n04;
    unsigned char n08;
    Pos_140A6A010 tC;
};

extern char g_0000000141D230B0[];   // 0x0000000141D230B0
// iblis: differs the parameters the caller really passes, and types of this unit
extern char g_0000000149D5FC70[];
static __forceinline bool sub_0000000140336790() { return dbg_140336790::sub_0000000140336790(); }
static __forceinline int sub_00000001404D26D0() { return dbg_1404D26D0::sub_00000001404D26D0(); }
void sub_00000001401235D0();   // 0x00000001401235D0

static __forceinline void sub_00000001404D1830(int nArg1, unsigned char nArg2, int nArg3, int nArg4, unsigned char nArg5)
{
    if (nArg5 && sub_0000000140336790())
    {
        ((Slot_1404D1830*)g_0000000149D5FC70)[nArg1 + sub_00000001404D26D0()] = Slot_1404D1830{ nArg3, nArg4, nArg2 };
        sub_00000001401235D0();
        return;
    }
    ((Slot_1404D1830*)g_0000000141D230B0)[nArg1] = Slot_1404D1830{ nArg3, nArg4, nArg2 };
}

}
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14039A190 {
static __forceinline long long sub_000000014039A190(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    D2_ASSERT(nArg1 >= 1 && nArg1 <= 3);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_1404D4850 {
struct D2DataTablesStrc;
struct Object_1404D4850;
struct Object_1404D4850
{
    char _unk0x00[0x11B0];
    unsigned char n11B0;                    // 0x11B0
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_000000014039A190(void* a0) { return (void*)(unsigned long long)dbg_14039A190::sub_000000014039A190((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumSkills(unsigned char nArg1)
{
    return sub_0000000140382210(sub_000000014039A190(&((Object_1404D4850*)DATATBLS_GetDataTables(nArg1))->n11B0));
}

}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit ? hUnit->nDataSet : 0;
}
#undef BC_ASSERT
}
struct D2ClientGlobalsStrc;
struct Object_1404FA4E0;
struct UNIT;
struct Object_1404FA4E0
{
    char _unk0x00[0x1];
    unsigned char n01;                      // 0x01
    unsigned short n02;                     // 0x02
    int n04;                                // 0x04
};
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x9CF];
    unsigned char n9CF;                     // 0x9CF
};

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams() { return (D2ClientGlobalsStrc*)dbg_1403341C0::GetGlobalInitParams(); }
static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
static __forceinline void sub_00000001404D1830(int a0, unsigned char a1, int a2, int a3, unsigned char a4) { dbg_1404D1830::sub_00000001404D1830(a0, (unsigned char)a1, a2, a3, (unsigned char)a4); }
static __forceinline int DataTablesGetNumSkills(unsigned char a0) { return dbg_1404D4850::DataTablesGetNumSkills((unsigned char)a0); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }

// 0x00000001400E4830
void sub_00000001400E4830(Object_1404FA4E0* pArg1)
{
    Object_1404FA4E0* pLocal1 = pArg1;
    unsigned short nLocal2 = pLocal1->n02;
    int nLocal3 = nLocal2 & 0x8000;
    int nLocal4 = nLocal2 & 0xFFF;
    unsigned char nLocal5 = Call_sub_000000014006B290(sub_0000000140367E00()) ? UnitGetGameVersion((UNIT const*)Call_sub_000000014006B290(sub_0000000140367E00())) : GetGlobalInitParams()->n9CF;
    if (nLocal4 > DataTablesGetNumSkills(nLocal5))
        nLocal4 = -1;
    int nLocal6 = pLocal1->n04;
    int nLocal7 = nLocal4;
    sub_00000001404D1830(pLocal1->n01, nLocal3 != 0 ? true : false, nLocal7, nLocal6, 0);
}
