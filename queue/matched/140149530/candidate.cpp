// The Debug build's source for this function (Iblis-2R-Debug 0x1404B9020) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1403341C0 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000149D28C20;

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_0000000149D28C20;
}

}
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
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
static __forceinline unsigned char sub_000000014036B020() { return (unsigned char)dbg_14036B020::sub_000000014036B020(); }
static __forceinline bool sub_000000014037A5C0(void* a0, void* a1) { return dbg_14037A5C0::sub_000000014037A5C0((void*)a0, (void*)a1); }

static __forceinline bool sub_000000014036B040()
{
    if (sub_000000014037A5C0(((char*)&(*(Settings_077F30**)&::dbg_14036B020::g_0000000141D22448)), 0))
    {
        return (E8)sub_000000014036B020() == (E8)1;
    }
    return false;
}

}
namespace dbg_140482050 {
struct Object_140482050;
#pragma pack(push, 1)
struct Object_140482050
{
    unsigned char n00;                      // 0x00
    int n01;                                // 0x01
    int n05;                                // 0x05
    int n09;                                // 0x09
    int n0D;                                // 0x0D
    int n11;                                // 0x11
    char _unk0x15[0x3];
};
#pragma pack(pop)

void sub_0000000140120D50(void*, int);   // 0x0000000140120D50

static __forceinline void sub_0000000140482050(unsigned char nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6)
{
    Object_140482050 tLocal1;
    tLocal1.n00 = nArg1;
    tLocal1.n01 = nArg2;
    tLocal1.n05 = nArg3;
    tLocal1.n09 = nArg4;
    tLocal1.n0D = nArg5;
    tLocal1.n11 = nArg6;
    sub_0000000140120D50(&tLocal1, 21);
}

}
namespace dbg_14049F170 {
static __forceinline int sub_000000014049F170(unsigned int nArg1, unsigned int nArg2)
{
    return (unsigned short)nArg1 | (unsigned short)nArg2 << 16;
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
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
}
namespace dbg_140A6D450 {
#define BC_ASSERT(...) ((void)0)
enum
{
    DEBUG_MAGIC_TAG = 0x1020304,
};
struct D2InventoryStrc;
struct D2InventoryStrc
{
    int dwDebugMagicTag;                    // 0x00
    char _unk0x04[0x3C];
    void* p40;                              // 0x40
};

static __forceinline void* INVENTORYGetHandItem(D2InventoryStrc* hInventory)
{
    BC_ASSERT(hInventory);
    if (!hInventory)
        return nullptr;
    D2InventoryStrc* pInventory = hInventory;
    BC_ASSERT(pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG);
    if (pInventory->dwDebugMagicTag != 0x1020304)
        return nullptr;
    return pInventory->p40;
}
#undef BC_ASSERT
}
namespace dbg_140A99E60 {
static __forceinline int sub_0000000140A99E60()
{
    return 43;
}

}
namespace dbg_140A99E70 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_00000001418FFAE0;   // 0x00000001418FFAE0
// iblis: differs the debug build's source gives it this type

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_00000001418FFAE0;
}

}
namespace dbg_140A8D100 {
struct Object_140A8D100;
struct Object_140A8D100_1;
struct Object_140A8D100_1
{
    short n00;                              // 0x00
    char _unk0x02[0x1A];
};
struct Object_140A8D100
{
    char _unk0x00[0x1C];
};

static __forceinline int sub_0000000140A99E60() { return dbg_140A99E60::sub_0000000140A99E60(); }
static __forceinline void* sub_0000000140A99E70() { return (void*)dbg_140A99E70::GetGlobalInitParams(); }

static __forceinline void* sub_0000000140A8D100(unsigned char nArg1, int nArg2)
{
    Object_140A8D100* pLocal1 = nullptr;
    for (int nLocal2 = 0; nLocal2 < sub_0000000140A99E60() && !pLocal1; ++nLocal2)
    {
        if (((Object_140A8D100_1*)sub_0000000140A99E70())[nLocal2].n00 == nArg2)
            pLocal1 = &((Object_140A8D100*)sub_0000000140A99E70())[nLocal2];
    }
    return pLocal1;
}

}
struct D2ClientGlobalsStrc;
struct D2InventoryStrc;
struct Object_1404B9020;
struct UNIT;
struct Object_1404B9020
{
    char _unk0x00[0xB];
    unsigned char n0B;                      // 0x0B
};
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x9CF];
    unsigned char n9CF;                     // 0x9CF
};

extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern unsigned short g_0000000141DEBCF4;   // 0x0000000141DEBCF4
extern int g_0000000141DEBD7C;   // 0x0000000141DEBD7C
static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams() { return (D2ClientGlobalsStrc*)dbg_1403341C0::GetGlobalInitParams(); }
static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
static __forceinline bool sub_000000014036B040() { return dbg_14036B040::sub_000000014036B040(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
static __forceinline void sub_0000000140482050(unsigned char a0, int a1, int a2, int a3, int a4, int a5) { dbg_140482050::sub_0000000140482050((unsigned char)a0, a1, a2, a3, a4, a5); }
static __forceinline int sub_000000014049F170(unsigned int a0, unsigned int a1) { return dbg_14049F170::sub_000000014049F170((unsigned int)a0, (unsigned int)a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
struct D2UnitStrc;
int sub_00000001402385C0(D2UnitStrc*, unsigned char, int);   // 0x00000001402385C0
static __forceinline int Call_sub_00000001402385C0(UNIT* a0, unsigned char a1, int a2) { return (int)sub_00000001402385C0((D2UnitStrc*)a0, (unsigned char)a1, a2); }
struct Unit;
struct Result_14013D160;
int sub_000000014023F460(void*, Unit*, int, Result_14013D160*, Result_14013D160*, unsigned char);   // 0x000000014023F460
static __forceinline int Call_sub_000000014023F460(void* a0, void* a1, int a2, void* a3, void* a4, unsigned char a5) { return (int)sub_000000014023F460((void*)a0, (Unit*)a1, a2, (Result_14013D160*)a3, (Result_14013D160*)a4, (unsigned char)a5); }
static __forceinline UNIT* INVENTORYGetHandItem(void* a0) { return (UNIT*)dbg_140A6D450::INVENTORYGetHandItem((dbg_140A6D450::D2InventoryStrc*)a0); }
static __forceinline void* sub_0000000140A8D100(unsigned char a0, int a1) { return (void*)dbg_140A8D100::sub_0000000140A8D100((unsigned char)a0, a1); }

// 0x0000000140149530
void sub_0000000140149530(int nArg1)
{
    unsigned char nLocal1 = Call_sub_000000014006B290(sub_0000000140367E00()) ? UnitGetGameVersion((UNIT const*)Call_sub_000000014006B290(sub_0000000140367E00())) : GetGlobalInitParams()->n9CF;
    Object_1404B9020* pLocal2 = (Object_1404B9020*)sub_0000000140A8D100(nLocal1, (short)g_0000000141DEBCF4);
    UNIT* pLocal3 = Call_sub_000000014006B290(sub_0000000140367E00());
    D2InventoryStrc* pLocal4 = Call_sub_0000000140236970(pLocal3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\npcmenu.cpp", 0xBEF);
    int nLocal5 = Call_sub_00000001402385C0(pLocal3, 0, !sub_000000014036B040() ? 1 : 0);
    UNIT* pLocal6 = INVENTORYGetHandItem(pLocal4);
    int nLocal7 = 0;
    int nLocal8 = 0;
    unsigned char nLocal9 = Call_sub_000000014023F460(pLocal4, pLocal6, nLocal5, &nLocal7, &nLocal8, 0) ? true : false;
    g_0000000141DEBD7C = 0;
    if (pLocal2 && pLocal2->n0B)
    {
        int nLocal10 = sub_000000014049F170(nLocal7, nLocal8);
        int nLocal11 = g_0000000141DEBCEC;
        int nLocal12 = pLocal2->n0B;
        sub_0000000140482050(46, nLocal12, nLocal11, nArg1, nLocal9, nLocal10);
    }
}
