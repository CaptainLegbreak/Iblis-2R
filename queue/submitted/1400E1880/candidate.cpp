// The Debug build's source for this function (Iblis-2R-Debug 0x1404F7500) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <new>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
struct D2AssertSite;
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
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_1403A13D0 {
extern char g_0000000149D2C700[];

static __forceinline void* sub_00000001403A13D0(int nArg1)
{
    return (void*)((long long)g_0000000149D2C700 + (long long)nArg1 * 0x400);
}

}
namespace dbg_1403A1430 {
struct Object_1403A1430;
struct Object_1403A1430
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    int n08;                                // 0x08
    char _unk0x0C[0x14C];
    Object_1403A1430* p158;                 // 0x158
};

#define DebugTrace(...) ((void)0)
#define _wassert(...) ((void)0)

static __forceinline void* sub_00000001403A1430(Object_1403A1430** pArg1, int nArg2, int nArg3, int nArg4)
{
    Object_1403A1430* pLocal1 = pArg1[nArg2];
    while (pLocal1)
    {
        if (pLocal1->n08 == nArg3)
        {
            if (pLocal1->n00 != nArg4)
            {
                DebugTrace((char const*)"current unit is %d, table is supposed to be %d\n", pLocal1->n00, nArg4);
                (void)(pLocal1->n00 == nArg4 || (_wassert((wchar_t const*)L"ptUnit->eType == eTOU", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\CUnit.cpp", 143), 0));
                pLocal1 = pLocal1->p158;
                continue;
            }
            return pLocal1;
        }
        pLocal1 = pLocal1->p158;
    }
    return nullptr;
}
#undef DebugTrace
#undef _wassert
}
namespace dbg_14039C750 {
static __forceinline void* sub_00000001403A13D0(int a0) { return (void*)dbg_1403A13D0::sub_00000001403A13D0(a0); }
static __forceinline void* sub_00000001403A1430(void* a0, int a1, int a2, int a3) { return (void*)dbg_1403A1430::sub_00000001403A1430((dbg_1403A1430::Object_1403A1430**)a0, a1, a2, a3); }

static __forceinline void* sub_000000014039C750(int nArg1, int nArg2)
{
    int nLocal1 = nArg1 & 0x7F;
    void* pLocal2 = sub_00000001403A13D0(nArg2);
    void* pLocal3 = sub_00000001403A1430(pLocal2, nLocal1, nArg1, nArg2);
    return pLocal3;
}

}
namespace dbg_1403A6F80 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2Array_1403A6F20
{
    int atElements[8];
    int& operator[](unsigned __int64 n);
};

__forceinline int& D2Array_1403A6F20::operator[](unsigned __int64 n)
{
    BC_ASSERT_ARGS(n < 8, "n < N", "n", sub_0000000140334FE0, n, 8);
    return atElements[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_1403A9640 {
static __forceinline int sub_00000001403A9640(void* pArg1)
{
    return 8;
}

}
namespace dbg_14039CEC0 {
struct UNIT;

extern char g_0000000149D2C6C0[];
static __forceinline void* sub_000000014039C750(int a0, int a1) { return (void*)dbg_14039C750::sub_000000014039C750(a0, a1); }
static __forceinline void* sub_00000001403A6F80(void* a0, void* a1) { return (void*)&((dbg_1403A6F80::D2Array_1403A6F20*)a0)->operator[]((unsigned __int64)(unsigned long long)a1); }
static __forceinline void* sub_00000001403A9640(void* a0) { return (void*)(unsigned long long)dbg_1403A9640::sub_00000001403A9640((void*)a0); }

static __forceinline UNIT* sub_000000014039CEC0(int nArg1)
{
    if ((unsigned long long)(unsigned int)nArg1 >= (unsigned long long)sub_00000001403A9640(g_0000000149D2C6C0))
        return nullptr;
    if (*(int*)sub_00000001403A6F80(g_0000000149D2C6C0, (void*)(unsigned long long)(unsigned int)nArg1) == -1)
        return nullptr;
    return (UNIT*)sub_000000014039C750(*(int*)sub_00000001403A6F80(g_0000000149D2C6C0, (void*)(unsigned long long)(unsigned int)nArg1), 0);
}

}
namespace dbg_1403453F0 {
extern void* g_0000000145B90A30[];

static __forceinline void** sub_00000001403453F0(void** pThis)
{
    *pThis = g_0000000145B90A30;
    return pThis;
}

}
namespace dbg_1436E8A00 {
struct sub_00000001436E8A00_Base
{
    void* pVTable;                                   // +0x00

    __forceinline sub_00000001436E8A00_Base() { dbg_1403453F0::sub_00000001403453F0((void**)this); }
};

extern void* g_000000014169AC80[];   // 0x000000014169AC80

struct sub_00000001436E8A00_Object : sub_00000001436E8A00_Base
{
    sub_00000001436E8A00_Object();
};

__forceinline sub_00000001436E8A00_Object::sub_00000001436E8A00_Object()
{
    pVTable = g_000000014169AC80;
}

}
namespace dbg_1436E8960 {
struct Allocator_1436E8960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_1436E8960 : Allocator_1436E8960
{
    __forceinline DefaultAllocator_1436E8960() { new (Rel_Place(), (void*)this) dbg_1436E8A00::sub_00000001436E8A00_Object(); }
};

extern DefaultAllocator_1436E8960 g_0000000141FA3C18;   // 0x0000000141FA3C18
// iblis: differs the debug build's source gives it this type

namespace bc {
Allocator_1436E8960* AllocatorInstance();
}

static __forceinline Allocator_1436E8960* bc::AllocatorInstance()
{
    static Allocator_1436E8960* s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_1436E8960();
    return s_pAllocator;
}

}
namespace dbg_1403A6B40 {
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
namespace dbg_1403A5990 {
void sub_00000001403A60F0(void*, void*);
static __forceinline void* sub_00000001403A6B40(void* a0) { return (void*)new (Rel_Place(), (void*)a0) dbg_1403A6B40::TaggedPointer_1403394C0(); }

static __forceinline void* sub_00000001403A5990(void* pArg1, void* pArg2)
{
    sub_00000001403A6B40(pArg1);
    sub_00000001403A60F0(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_1403A6BD0 {
static __forceinline void* sub_00000001403A5990(void* a0, void* a1) { return (void*)dbg_1403A5990::sub_00000001403A5990((void*)a0, (void*)a1); }

static __forceinline void* sub_00000001403A6BD0(void* pArg1, void* pArg2)
{
    sub_00000001403A5990(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_1403A6CF0 {
struct Object_140384EC0;
struct Object_140384EC0
{
    unsigned char n00;                      // 0x00
};

static __forceinline void* sub_00000001403A6BD0(void* a0, void* a1) { return (void*)dbg_1403A6BD0::sub_00000001403A6BD0((void*)a0, (void*)a1); }

static __forceinline void* sub_00000001403A6CF0(void* pArg1, Object_140384EC0* pArg2)
{
    void* pLocal1 = pArg1;
    sub_00000001403A6BD0(pLocal1, &pArg2->n00);
    return pArg1;
}

}
namespace dbg_1403A6A60 {
typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
namespace bc
{
static __forceinline IAllocator_415AEB00* AllocatorInstance() { return (IAllocator_415AEB00*)dbg_1436E8960::bc::AllocatorInstance(); }
}

struct PayloadInfo_14007FF80
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);

struct Slot_14007FF80
{
    unsigned long long nValue;
    char aStorage[0x10];

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }

    __forceinline void sub_00000001403A6CF0(Slot_14007FF80* a0) { dbg_1403A6CF0::sub_00000001403A6CF0((void*)this, (dbg_1403A6CF0::Object_140384EC0*)a0); }
};

struct Record_1410B92B0_1403832F0
{
    Slot_14007FF80 tPayload;                // 0x00
    char pad28[0x10];
    void* pExtra;                           // 0x28

    Record_1410B92B0_1403832F0(Record_1410B92B0_1403832F0&& other);
};

__forceinline Record_1410B92B0_1403832F0::Record_1410B92B0_1403832F0(Record_1410B92B0_1403832F0&& other)
{
    tPayload.sub_00000001403A6CF0(&other.tPayload);
    pExtra = other.pExtra;
}

}
namespace dbg_1403A8160 {
struct Object_1414CBC00;

void sub_00000001403A87E0(Object_1414CBC00*);
void sub_00000001403A88E0(void*);
void* sub_00000001403A8AE0(void*);

static __forceinline void sub_00000001403A8160(void* pArg1)
{
    void* pLocal1 = sub_00000001403A8AE0(pArg1);
    if (pLocal1)
    {
        sub_00000001403A87E0((Object_1414CBC00*)pLocal1);
        sub_00000001403A88E0(pArg1);
    }
}

}
namespace dbg_1403A6DC0 {
struct UNIT;

static __forceinline UNIT* sub_00000001403A8160(UNIT* a0) { dbg_1403A8160::sub_00000001403A8160((void*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_00000001403A6DC0(UNIT* pUnit)
{
    return sub_00000001403A8160(pUnit);
}

}
namespace dbg_1403A6E00 {
struct UNIT;

static __forceinline UNIT* sub_00000001403A6DC0(UNIT* a0) { return (UNIT*)dbg_1403A6DC0::sub_00000001403A6DC0((dbg_1403A6DC0::UNIT*)a0); }

static __forceinline UNIT* sub_00000001403A6E00(UNIT* pUnit)
{
    return sub_00000001403A6DC0(pUnit);
}

}
namespace dbg_1403A6ED0 {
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

    __forceinline ~Table_140AAD6B0() noexcept { dbg_1403A6E00::sub_00000001403A6E00((dbg_1403A6E00::UNIT*)this); }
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
namespace dbg_1403A6D70 {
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

    __forceinline ~Table_140AAD6B0() noexcept { ((dbg_1403A6ED0::Owner_140AAD6B0*)this)->~Owner_140AAD6B0(); }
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
namespace dbg_1403A7200 {
void* sub_00000001403A8AE0(void* pObject);

static __forceinline bool sub_00000001403A7200(void* pObject)
{
    return sub_00000001403A8AE0(pObject) != nullptr;
}

}
namespace dbg_1403A7280 {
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

    __forceinline ~Table_140AAD6B0() noexcept { dbg_1403A7200::sub_00000001403A7200((void*)this); }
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
namespace dbg_1403A9500 {
static __forceinline long long sub_00000001403A9500(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1403A9560 {
struct Object_140396520;
struct Object_140396520_1;
struct Object_140396520_1
{
    Object_140396520* p00;                  // 0x00
    void* p08;                              // 0x08
};
struct Object_140396520
{
    char _unk0x00[0x30];
};

static __forceinline void* sub_00000001403A9560(Object_140396520_1* pArg1)
{
    return &pArg1->p00[(long long)pArg1->p08];
}

}
namespace dbg_140A2E750 {
struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();
    char aData[0x38];
};

struct Object_0000000140755B80
{
    Object_0000000140755B80();
    ~Object_0000000140755B80();
    void Clear();

    char aHead[0x20];                       // 0x00
    Member_0000000140064AF0 tMember;        // 0x20
};

static __forceinline Object_0000000140755B80* sub_0000000140A2E750()
{
    static Object_0000000140755B80 s_tObject;
    return &s_tObject;
}

}
namespace dbg_140A2E7F0 {
static __forceinline // 0x0000000140A2E7F0
unsigned char sub_0000000140A2E7F0(const unsigned char* pValue)
{
    return *pValue;
}

}
namespace dbg_140A2E730 {
struct sub_0000000140A2E750_Record;

static __forceinline sub_0000000140A2E750_Record* sub_0000000140A2E750() { return (sub_0000000140A2E750_Record*)dbg_140A2E750::sub_0000000140A2E750(); }
static __forceinline bool sub_0000000140A2E7F0(sub_0000000140A2E750_Record* a0) { return (bool)dbg_140A2E7F0::sub_0000000140A2E7F0((const unsigned char*)a0); }

static __forceinline bool sub_0000000140A2E730()
{
    return (bool)sub_0000000140A2E7F0(sub_0000000140A2E750());
}

}
namespace dbg_1403A8BE0 {
struct Object_140390050;
struct Object_140390050_1;
struct Object_140390050_2;
struct Object_140396520_1;
struct Object_140390050_2
{
    char _unk0x00[0x30];
};
struct Object_140390050_1
{
    unsigned char n00;                      // 0x00
};
struct Object_140390050
{
    char _unk0x00[0x30];
};

static __forceinline void* sub_00000001403A6A60(void* a0, void* a1) { return (void*)new (Rel_Place(), (void*)a0) dbg_1403A6A60::Record_1410B92B0_1403832F0((dbg_1403A6A60::Record_1410B92B0_1403832F0&&)*(dbg_1403A6A60::Record_1410B92B0_1403832F0*)a1); }
static __forceinline void sub_00000001403A6D70(void* a0) { ((dbg_1403A6D70::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
static __forceinline bool sub_00000001403A7280(void* a0) { ((dbg_1403A7280::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); return (bool)0; }
void sub_00000001403A7E40(void*, void*);
static __forceinline void* sub_00000001403A9500(void* a0) { return (void*)(unsigned long long)dbg_1403A9500::sub_00000001403A9500((char*)a0); }
static __forceinline void* sub_00000001403A9560(Object_140396520_1* a0) { return (void*)dbg_1403A9560::sub_00000001403A9560((dbg_1403A9560::Object_140396520_1*)a0); }
static __forceinline bool sub_0000000140A2E730() { return (bool)dbg_140A2E730::sub_0000000140A2E730(); }

static __forceinline void sub_00000001403A8BE0(Object_140390050_1* pArg1, void* pArg2)
{
    if (!sub_0000000140A2E730())
        return;
    for (Object_140390050* pLocal1 = (Object_140390050*)sub_00000001403A9500(&pArg1->n00); (void*)pLocal1 != (void*)sub_00000001403A9560((Object_140396520_1*)(&pArg1->n00)); ++pLocal1)
    {
        Object_140390050_2 tLocal2;
        sub_00000001403A6A60(&tLocal2, pLocal1);
        if (sub_00000001403A7280(&tLocal2))
            sub_00000001403A7E40(&tLocal2, pArg2);
        sub_00000001403A6D70(&tLocal2);
    }
}

}
namespace dbg_1403A9220 {
struct sub_00000001403A9220_Object
{
    char unk0x00[0x188];
    char aField[1];    // +0x188
};

static __forceinline char* sub_00000001403A9220(sub_00000001403A9220_Object* pObject)
{
    return pObject->aField;
}

}
namespace dbg_1409D5F80 {
struct D2SkillStrc
{
    char _unk0x00[0x14];
    int dwFlags;                            // 0x14
};

static __forceinline int SKILLS_GetFlags(D2SkillStrc* pArg1)
{
    D2SkillStrc* pLocal1 = pArg1;
    if (pLocal1)
        return pLocal1->dwFlags;
    else
        return 0;
}

}
namespace dbg_1409D4A20 {
struct D2SkillStrc;
struct D2SkillListStrc
{
    char _unk0x00[0x18];
    void* p18;                              // 0x18
};

static __forceinline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pArg1)
{
    if (!pArg1)
        return nullptr;
    return (D2SkillStrc*)pArg1->p18;
}

}
namespace dbg_1409F64E0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1404A1AD0_1;
struct D2SkillStrc;
struct Object_1404F5690;
struct Object_1404F5690_1;
struct D2PlayerDataStrc;
struct ACT;
struct D2DynamicPathStrc;
struct UNIT;
struct D2StatListExStrc;
struct D2GameStrc;
struct D2SkillListStrc;
struct Object_140C1E780;
typedef void (*Fn_140E5E130)(void*, void*);

struct D2SkillStrc
{
    Object_1404A1AD0_1* pSkillsTxt;                  // +0x00
    D2SkillStrc* pNextSkill;                         // +0x08
    int n10;                                         // +0x10
    unsigned int dwFlags;                            // +0x14
    int n18;                                         // +0x18
    int n1C;                                         // +0x1C
    int n20;                                         // +0x20
    union
    {
        unsigned char n24;                           // +0x24
        int nParam1;                                 // +0x24
    };
    int n28;                                         // +0x28
    int n2C;                                         // +0x2C
    int n30;                                         // +0x30
    unsigned char quantity;                          // +0x34
    char _unk0x35[0x3];
    Fn_140E5E130 p38;                                // +0x38
    int n40;                                         // +0x40
    char _unk0x44[0x8];
    union
    {
        int n4C;                                     // +0x4C
        int nOwnerGUID;                              // +0x4C
    };
    int nCharges;                                    // +0x50
};

struct D2SkillListStrc
{
    D2SkillStrc* p00;                                // +0x00
    Object_1404F5690* p08;                           // +0x08
    Object_1404F5690_1* p10;                         // +0x10
    void* p18;                                       // +0x18
    void* p20;                                       // +0x20
};

struct UNIT
{
    int eType;                                       // +0x00
    union
    {
        int dwClassId;                               // +0x04
        short n04;                                   // +0x04
    };
    union
    {
        int dwUnitId;                                // +0x08
        int n08;                                     // +0x08
    };
    int dwAnimMode;                                  // +0x0C
    D2PlayerDataStrc* uTypeData;                     // +0x10
    unsigned char nAct;                              // +0x18
    char _unk0x19[0x7];
    ACT* pDrlgAct;                                   // +0x20
    unsigned char n28;                               // +0x28
    char _unk0x29[0xB];
    int dwGameVersion;                               // +0x34
    D2DynamicPathStrc* pDynamicPath;                 // +0x38
    void* hAnimSequence;                             // +0x40
    unsigned int n48;                                // +0x48
    int nSeqCurrentFramePrecise;                     // +0x4C
    int n50;                                         // +0x50
    unsigned int dwSeqSpeed;                         // +0x54
    int n58;                                         // +0x58
    char _unk0x5C[0x4];
    int n60;                                         // +0x60
    char _unk0x64[0x4];
    short wAnimSpeed;                                // +0x68
    unsigned char nActionFrame;                      // +0x6A
    char _unk0x6B[0x5];
    UNIT* pUpdateUnit;                               // +0x70
    void* pRoomTileData;                             // +0x78
    char _unk0x80[0x8];
    D2StatListExStrc* pStatListEx;                   // +0x88
    unsigned char n90;                               // +0x90
    char _unk0x91[0x17];
    void* pUnitSfxData;                              // +0xA8
    char _unk0xB0[0x2];
    union
    {
        short nB2;                                   // +0xB2
        unsigned short nUpdateType;                  // +0xB2
    };
    char _unk0xB4[0x4];
    UNIT* pB8;                                       // +0xB8
    void* pQuestEventList;                           // +0xC0
    unsigned char nC8;                               // +0xC8
    char _unk0xC9[0x7];
    void* pD0;                                       // +0xD0
    D2GameStrc* pGame;                               // +0xD8
    char _unk0xE0[0x8];
    int nE8;                                         // +0xE8
    int nEC;                                         // +0xEC
    char _unk0xF0[0x8];
    void* pHoverText;                                // +0xF8
    D2SkillListStrc* pSkills;                        // +0x100
    Object_140C1E780* p108;                          // +0x108
    int dwNodeIndex;                                 // +0x110
    char _unk0x114[0x4];
    unsigned int dwTickCount;                        // +0x118
    char _unk0x11C[0x8];
    unsigned int dwFlags;                            // +0x124
    char _unk0x128[0x4];
    int n12C;                                        // +0x12C
    int nTargetListNo;                               // +0x130
    char _unk0x134[0x4];
    unsigned long long nTimestamp;                   // +0x138
    char _unk0x140[0x10];
    UNIT* pChangeNextUnit;                           // +0x150
    UNIT* p158;                                      // +0x158
    UNIT* ptRoomNext;                                // +0x160
    char _unk0x168[0x10];
    int cachedType;                                  // +0x178
    int cachedKind;                                  // +0x17C
    int width;                                       // +0x180
    int height;                                      // +0x184
    int field188;                                    // +0x188
    unsigned char n18C;                              // +0x18C
    char _unk0x18D[0x3];
    int n190;                                        // +0x190
    int n194;                                        // +0x194
    int n198;                                        // +0x198
    int n19C;                                        // +0x19C
    int n1A0;                                        // +0x1A0
    int n1A4;                                        // +0x1A4
    unsigned char n1A8;                              // +0x1A8
    char _unk0x1A9[0x3];
    int n1AC;                                        // +0x1AC
    int n1B0;                                        // +0x1B0
    union
    {
        bool b1B4;                                   // +0x1B4
        unsigned char n1B4;                          // +0x1B4
    };
    char _unk0x1B5[0x1];
    unsigned short n1B6;                             // +0x1B6
    unsigned short n1B8;                             // +0x1B8
    union
    {
        unsigned char n1BA;                          // +0x1BA
        unsigned char portalDestLevelId;             // +0x1BA
    };
    char _unk0x1BB[0x2];
    unsigned char nDataSet;                          // +0x1BD
};

static __forceinline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* a0) { return (D2SkillStrc*)dbg_1409D4A20::SKILLS_GetUsedSkillFromSkillList((dbg_1409D4A20::D2SkillListStrc*)a0); }

static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return SKILLS_GetUsedSkillFromSkillList(hUnit->pSkills);
}
#undef BC_ASSERT
}
namespace dbg_1404A13E0 {
struct D2SkillStrc;
struct Object_1404A1940;
struct UNIT;
struct Object_1404A13E0;
struct Object_1404A13E0_1;
struct Object_1404A13E0
{
    int n00;                            // 0x00
    char _unk0x04[0x8];
};
struct Object_1404A13E0_1
{
    char _unk0x00[0xC];
    unsigned int n0C;                   // 0x0C
};

extern Object_1404A1940 g_0000000149956C70[];
static __forceinline int SKILLS_GetFlags(D2SkillStrc* a0) { return dbg_1409D5F80::SKILLS_GetFlags((dbg_1409D5F80::D2SkillStrc*)a0); }
static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* a0) { return (D2SkillStrc*)dbg_1409F64E0::UNITS_GetUsedSkill((dbg_1409F64E0::UNIT*)a0); }

static __forceinline bool sub_00000001404A13E0(Object_1404A13E0_1* pArg1)
{
    unsigned char nLocal1 = 0;
    if (((Object_1404A13E0*)g_0000000149956C70)[pArg1->n0C].n00 == 1)
    {
        nLocal1 = 1;
    }
    else
    {
        if (((Object_1404A13E0*)g_0000000149956C70)[pArg1->n0C].n00 == 2)
        {
            void* pLocal2 = UNITS_GetUsedSkill((UNIT*)pArg1);
            if (pLocal2)
            {
                nLocal1 = (unsigned char)(SKILLS_GetFlags((D2SkillStrc*)pLocal2) & 1);
            }
        }
    }
    return *(bool*)&nLocal1;
}

}
namespace dbg_1409E9F30 {
struct Object_1409E9F30;
struct Object_1409E9F30
{
    char _unk0x00[0x48];
    int n48;                                // 0x48
};

static __forceinline int sub_00000001409E9F30(Object_1409E9F30* pArg1)
{
    Object_1409E9F30* pLocal1 = pArg1;
    return pLocal1->n48 & 0x20;
}

}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_14090C630 {
struct Object_14090C630;
struct Object_14090C630
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};

int sub_0000000140A2A010(void*);
#define _wassert(...) ((void)0)

static __forceinline int RoomGetLevelID(void* pArg1)
{
    if (!pArg1)
    {
        return 0;
    }
    Object_14090C630* pLocal1 = (Object_14090C630*)pArg1;
    pLocal1 || (_wassert(L"ptRoom", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Dungeon\\Dungeon.cpp", 855), 0);
    return sub_0000000140A2A010(pLocal1->p18);
}
#undef _wassert
}
namespace dbg_1409A6350 {
static __forceinline int sub_00000001409A6350(int nArg1)
{
    int nLocal1 = nArg1;
    if (!(nLocal1 != 1 && nLocal1 != 40 && nLocal1 != 75 && nLocal1 != 103 && nLocal1 != 109))
        return 1;
    return 0;
}

}
namespace dbg_14090D300 {
struct ROOM;
struct Room;

static __forceinline int DUNGEON_GetLevelIdFromRoom(ROOM* a0) { return dbg_14090C630::RoomGetLevelID((void*)a0); }
static __forceinline int sub_00000001409A6350(int a0) { return dbg_1409A6350::sub_00000001409A6350(a0); }

static __forceinline int DungeonTestRoomTown(Room* pArg1)
{
    if (!pArg1)
        return 0;
    return sub_00000001409A6350(DUNGEON_GetLevelIdFromRoom((ROOM*)pArg1));
}

}
namespace dbg_1409E8D60 {
struct Object_1409E8D60;
struct Object_1409E8D60
{
    char _unk0x00[0x20];
    void* p20;                              // 0x20
};

static __forceinline void* sub_00000001409E8D60(Object_1409E8D60* pArg1)
{
    Object_1409E8D60* pLocal1 = pArg1;
    return pLocal1->p20;
}

}
namespace dbg_1409F7870 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409E8D60;
struct ROOM;
struct UNIT;
struct UNIT
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x34];
    Object_1409E8D60* p38;                  // 0x38
};
struct Object_1409E8D60
{
    void* p00;                              // 0x00
};

static __forceinline void* sub_00000001409E8D60(Object_1409E8D60* a0) { return (void*)dbg_1409E8D60::sub_00000001409E8D60((dbg_1409E8D60::Object_1409E8D60*)a0); }

static __forceinline ROOM* UnitGetRoom(UNIT* pArg1)
{
    UNIT* ptUnit = pArg1;
    BC_ASSERT(ptUnit);
    Object_1409E8D60* pLocal1;
    switch (ptUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pLocal1 = ptUnit->p38;
        return (ROOM*)pLocal1->p00;
    }
    if (ptUnit->p38)
        return (ROOM*)sub_00000001409E8D60(ptUnit->p38);
    else
        return nullptr;
}
#undef BC_ASSERT
}
namespace dbg_140391EC0 {
struct ROOM;
struct Room;
struct UNIT;

static __forceinline int DungeonTestRoomTown(Room* a0) { return dbg_14090D300::DungeonTestRoomTown((dbg_14090D300::Room*)a0); }
static __forceinline ROOM* UnitGetRoom(UNIT* a0) { return (ROOM*)dbg_1409F7870::UnitGetRoom((dbg_1409F7870::UNIT*)a0); }

static __forceinline int sub_0000000140391EC0(UNIT* pArg1)
{
    if (!pArg1)
        return 1;
    ROOM* pLocal1 = UnitGetRoom(pArg1);
    if (!pLocal1)
        return 1;
    if (DungeonTestRoomTown((Room*)pLocal1))
        return 1;
    return 0;
}

}
namespace dbg_14037F4A0 {
static __forceinline void sub_000000014037F4A0(void* pArg1, void* pArg2, unsigned char nArg3)
{
}

}
namespace dbg_14059C2D0 {
struct Object_140396740;
struct Object_140396740
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_000000014037F4A0(void* a0, void* a1, unsigned char a2) { dbg_14037F4A0::sub_000000014037F4A0((void*)a0, (void*)a1, (unsigned char)a2); }

static __forceinline void sub_000000014059C2D0(Object_140396740* pArg1)
{
    unsigned char nLocal1;
    sub_000000014037F4A0(pArg1->p00, (int*)pArg1->p00 + (pArg1->n08), nLocal1);
    pArg1->n08 = 0;
}

}
namespace dbg_14091C7B0 {
void sub_0000000140920EB0(void* pArg0, int nArg);

static __forceinline void sub_000000014091C7B0(void* pArg0)
{
    sub_0000000140920EB0(pArg0, 0);
}

}
namespace dbg_140921120 {
struct Object_14046D0C0;
struct Object_14046D0C0
{
    char _unk0x00[0x98];
    unsigned char n98;                      // 0x98
};

void sub_000000014046CFD0(void*);
void sub_000000014046D180(void*);
namespace _bcObjectPoolBase {
void sub_0000000140B4DDE0(void*, char*);   // 0x0000000140B4DDE0
static __forceinline void Call_sub_0000000140B4DDE0(void* a0, void* a1) { sub_0000000140B4DDE0((void*)a0, (char*)a1); }
}

static __forceinline void sub_0000000140921120(Object_14046D0C0* pArg1, void* pArg2)
{
    sub_000000014046CFD0(&pArg1->n98);
    _bcObjectPoolBase::Call_sub_0000000140B4DDE0(pArg1, pArg2);
    sub_000000014046D180(&pArg1->n98);
}

}
namespace dbg_140921060 {
static __forceinline void sub_000000014091C7B0(void* a0) { dbg_14091C7B0::sub_000000014091C7B0((void*)a0); }
static __forceinline void sub_0000000140921120(void* a0, void* a1) { dbg_140921120::sub_0000000140921120((dbg_140921120::Object_14046D0C0*)a0, (void*)a1); }

static __forceinline void sub_0000000140921060(void* pArg1, void* pArg2)
{
    sub_000000014091C7B0(pArg2);
    sub_0000000140921120(pArg1, pArg2);
}

}
namespace dbg_14091C7D0 {
void sub_0000000140920F00(void* pArg0, int nArg);

static __forceinline void sub_000000014091C7D0(void* pArg0)
{
    sub_0000000140920F00(pArg0, 0);
}

}
namespace dbg_140921180 {
struct Object_14046D0C0;
struct Object_14046D0C0
{
    char _unk0x00[0x98];
    unsigned char n98;                      // 0x98
};

void sub_000000014046CFD0(void*);
void sub_000000014046D180(void*);
namespace _bcObjectPoolBase {
void sub_0000000140B4DDE0(void*, char*);   // 0x0000000140B4DDE0
static __forceinline void Call_sub_0000000140B4DDE0(void* a0, void* a1) { sub_0000000140B4DDE0((void*)a0, (char*)a1); }
}

static __forceinline void sub_0000000140921180(Object_14046D0C0* pArg1, void* pArg2)
{
    sub_000000014046CFD0(&pArg1->n98);
    _bcObjectPoolBase::Call_sub_0000000140B4DDE0(pArg1, pArg2);
    sub_000000014046D180(&pArg1->n98);
}

}
namespace dbg_1409210A0 {
static __forceinline void sub_000000014091C7D0(void* a0) { dbg_14091C7D0::sub_000000014091C7D0((void*)a0); }
static __forceinline void sub_0000000140921180(void* a0, void* a1) { dbg_140921180::sub_0000000140921180((dbg_140921180::Object_14046D0C0*)a0, (void*)a1); }

static __forceinline void sub_00000001409210A0(void* pArg1, void* pArg2)
{
    sub_000000014091C7D0(pArg2);
    sub_0000000140921180(pArg1, pArg2);
}

}
namespace dbg_14091CC50 {
static __forceinline void sub_000000014091CC50(void* pArg1, void* pArg2, unsigned char nArg3)
{
}

}
namespace dbg_140922720 {
struct Object_14048D3E0;
struct Object_14048D3E0
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_000000014091CC50(void* a0, void* a1, unsigned char a2) { dbg_14091CC50::sub_000000014091CC50((void*)a0, (void*)a1, (unsigned char)a2); }

static __forceinline void sub_0000000140922720(Object_14048D3E0* pArg1)
{
    unsigned char nLocal1;
    sub_000000014091CC50(pArg1->p00, (void**)pArg1->p00 + (pArg1->n08), nLocal1);
    pArg1->n08 = 0;
}

}
namespace dbg_1409195B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT_TEXT_MESSAGE(expr, text, message) ((void)0)
#define BC_ASSERT_TEXT_MESSAGE_sub_00000001405831B0(expr, text, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_00000001403AE2F0(D2AssertSite*, const char*, ...);

bool sub_00000001405831B0(D2AssertSite*, const char*, ...);

struct D2AssertSite;
struct Object_1409176B0;
struct Object_1409195B0;
struct Object_1409195B0_1;
struct Object_1409195B0_2;
struct Object_1409195B0
{
    char _unk0x00[0x1C];
    int n1C;                            // 0x1C
    char _unk0x20[0x10];
    unsigned char n30;                  // 0x30
};
struct Object_1409195B0_1
{
    char _unk0x00[0x90];
    void* p90;                          // 0x90
    void* p98;                          // 0x98
    char _unk0xA0[0x8];
    unsigned char nA8;                  // 0xA8
    char _unk0xA9[0x17];
    unsigned char nC0;                  // 0xC0
};
struct Object_1409195B0_2
{
    void* p00;                          // 0x00
    char _unk0x08[0x14];
    int n1C;                            // 0x1C
    char _unk0x20[0x48];
    void* p68;                          // 0x68
    char _unk0x70[0x8];
    void* p78;                          // 0x78
};

extern char g_0000000149E90940[];
extern char g_0000000149E909E0[];
static __forceinline void sub_000000014059C2D0(void* a0) { dbg_14059C2D0::sub_000000014059C2D0((dbg_14059C2D0::Object_140396740*)a0); }
void sub_00000001409116E0(unsigned char, Object_1409176B0*);
static __forceinline void sub_0000000140921060(void* a0, void* a1) { dbg_140921060::sub_0000000140921060((void*)a0, (void*)a1); }
static __forceinline void sub_00000001409210A0(void* a0, void* a1) { dbg_1409210A0::sub_00000001409210A0((void*)a0, (void*)a1); }

static __forceinline void sub_0000000140922720(void* a0) { dbg_140922720::sub_0000000140922720((dbg_140922720::Object_14048D3E0*)a0); }

static __forceinline void sub_00000001409195B0(unsigned char nArg1, Object_1409195B0* pArg2)
{
    sub_00000001409116E0(nArg1, (Object_1409176B0*)pArg2);
    sub_0000000140922720(&pArg2->n30);
    if (pArg2->n1C & 0x80000000)
    {
        Object_1409195B0_1* pLocal1 = (Object_1409195B0_1*)pArg2;
        Object_1409195B0_2* pLocal2 = (Object_1409195B0_2*)pLocal1->p90;
        while (pLocal2)
        {
            pLocal2->p78 = 0;
            pLocal2->p00 = 0;
            void* pLocal3 = pLocal2->p68;
            if (!(pLocal2->n1C & 0x80000000))
            {
                if (pLocal1->p90 == pLocal2)
                {
                    pLocal1->p90 = pLocal3;
                }
                sub_00000001409195B0(nArg1, (Object_1409195B0*)pLocal2);
                pLocal3 = pLocal1->p90;
            }
            else
            {
                BC_ASSERT_TEXT_MESSAGE(false, "0", "A Unit Stats object was added to the children list, this will leak");
            }
            pLocal2 = (Object_1409195B0_2*)pLocal3;
        }
        pLocal2 = (Object_1409195B0_2*)pLocal1->p98;
        while (pLocal2)
        {
            pLocal2->p78 = 0;
            pLocal2->p00 = 0;
            void* pLocal4 = pLocal2->p68;
            if (!(pLocal2->n1C & 0x80000000))
            {
                if (pLocal1->p98 == pLocal2)
                {
                    pLocal1->p98 = pLocal4;
                }
                sub_00000001409195B0(nArg1, (Object_1409195B0*)pLocal2);
                pLocal4 = pLocal1->p98;
            }
            else
            {
                BC_ASSERT_TEXT_MESSAGE(false, "0", "A Unit Stats object was added to the inactive list, this will leak");
            }
            pLocal2 = (Object_1409195B0_2*)pLocal4;
        }
        sub_0000000140922720(&pLocal1->nA8);
        sub_000000014059C2D0(&pLocal1->nC0);
        sub_00000001409210A0(g_0000000149E909E0, pLocal1);
        BC_ASSERT_TEXT_MESSAGE_sub_00000001405831B0((!sub_0000000140921300(g_0000000149E909E0) || sub_00000001409212C0(g_0000000149E90940)), "s_StatsPool.IsEmpty()", "We have leaked Stats when the unit stats have all been deleted");
        return;
    }
    sub_0000000140921060(g_0000000149E90940, pArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT_TEXT_MESSAGE
#undef BC_ASSERT_TEXT_MESSAGE_sub_00000001405831B0
#undef BC_ASSERT
}
namespace dbg_1409147C0 {
struct Object_1409147C0;
struct Object_1409147C0
{
    char _unk0x00[0x1C];
    int n1C;                            // 0x1C
};

static __forceinline void sub_00000001409195B0(unsigned char a0, void* a1) { dbg_1409195B0::sub_00000001409195B0((unsigned char)a0, (dbg_1409195B0::Object_1409195B0*)a1); }

static __forceinline void sub_00000001409147C0(unsigned char nArg1, Object_1409147C0* pArg2)
{
    if (!pArg2)
    {
        return;
    }
    if (pArg2->n1C & 0x80000000)
    {
        return;
    }
    sub_00000001409195B0(nArg1, pArg2);
}

}
namespace dbg_1405780A0 {
static __forceinline long long sub_00000001405780A0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140573F50 {
struct D2DataTablesStrc;
struct Object_140573F50;
struct Object_140573F50
{
    char _unk0x00[0x290];
    unsigned char n290;                     // 0x290
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001405780A0(void* a0) { return (void*)(unsigned long long)dbg_1405780A0::sub_00000001405780A0((char*)a0); }
D2DataTablesStrc const* sub_0000000140924590(unsigned char);

static __forceinline int DataTablesGetNumStates(unsigned char nArg1)
{
    return sub_0000000140382210(sub_00000001405780A0(&((Object_140573F50*)sub_0000000140924590(nArg1))->n290));
}

}
namespace dbg_140913940 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct UNIT;
struct Object_140913940;
struct Object_140913940_1;
struct Object_140913940_2;
struct Object_140913940_3;
struct Object_140913940
{
    char _unk0x00[0x1C];
    int n1C;                            // 0x1C
    char _unk0x20[0xAD0];
    int aAF0[1];
};
struct Object_140913940_1
{
    int _unk0x00[1];
};
struct Object_140913940_2
{
    int n00;                            // 0x00
};
struct Object_140913940_3
{
    char _unk0x00[0x10];
    unsigned char a10[1];
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
extern char g_00000001460164C0[];
static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
struct Record_140180910;
Record_140180910* sub_0000000140180910(unsigned char, int);   // 0x0000000140180910
static __forceinline void* Call_sub_0000000140180910(unsigned char a0, int a1) { return (void*)sub_0000000140180910((unsigned char)a0, a1); }
struct Unit_140255BE0;
void* sub_0000000140255BE0(Unit_140255BE0*, unsigned int);   // 0x0000000140255BE0
static __forceinline int Call_sub_0000000140255BE0(UNIT* a0, int a1) { return (int)(unsigned long long)sub_0000000140255BE0((Unit_140255BE0*)a0, (unsigned int)a1); }
unsigned char sub_00000001409F3830(UNIT const*);
void sub_00000001409F3AA0(UNIT*, int, int);
D2StatListExStrc* sub_00000001409F4E40(UNIT*);

static __forceinline void sub_0000000140913940(void* hUnit, int nState, int nArg3)
{
    BC_ASSERT_TEXT(hUnit, "hUnit");
    if (!hUnit)
    {
        return;
    }
    Object_140913940* pLocal1 = (Object_140913940*)sub_00000001409F4E40((UNIT*)hUnit);
    if (!pLocal1)
    {
        return;
    }
    BC_ASSERT_TEXT(nState, "nState != 0");
    BC_ASSERT_TEXT(pLocal1->n1C & 0x80000000, "((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))");
    if (!(pLocal1->n1C & 0x80000000))
    {
        return;
    }
    BC_ASSERT_TEXT(nState >= 0 && nState < 511, "nState >= 0 && nState < MAX_STATES");
    if (nState < 0 || nState >= 511)
    {
        return;
    }
    int nLocal2 = pLocal1->aAF0[nState >> 5] & ((int*)((unsigned int*)g_dwBitMasks))[nState & 31];
    if (nArg3)
    {
        pLocal1->aAF0[nState >> 5] |= ((int*)((unsigned int*)g_dwBitMasks))[nState & 31];
    }
    else
    {
        pLocal1->aAF0[nState >> 5] &= ((int*)g_00000001460164C0)[nState & 31];
    }
    if ((!nLocal2 && nArg3) || (nLocal2 && !nArg3))
    {
        unsigned char nLocal3 = sub_00000001409F3830((UNIT const*)hUnit);
        int nLocal4 = ((int*)((unsigned int*)g_dwBitMasks))[nState & 31];
        Object_140913940_2* pLocal5 = (Object_140913940_2*)((int*)(&pLocal1->aAF0[(DataTablesGetNumStates(nLocal3) + 31) / 32]) + (nState >> 5));
        int nLocal6 = pLocal5->n00;
        pLocal5->n00 = nLocal6 | nLocal4;
        Object_140913940_3* pLocal7 = (Object_140913940_3*)Call_sub_0000000140180910(nLocal3, nState);
        if (!pLocal7)
        {
            return;
        }
        if (nArg3 && pLocal7->a10[2] & 0x2)
        {
            sub_00000001409F3AA0((UNIT*)hUnit, 8, 1);
            return;
        }
        if (!nArg3 && pLocal7->a10[2] & 0x2 && !Call_sub_0000000140255BE0((UNIT*)hUnit, 17))
        {
            sub_00000001409F3AA0((UNIT*)hUnit, 8, 0);
        }
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409D1BD0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
static __forceinline void sub_0000000140913940(void* a0, int a1, int a2) { dbg_140913940::sub_0000000140913940((void*)a0, a1, a2); }
unsigned char sub_00000001409F3830(UNIT const*);
struct D2UnitStrc;
void sub_0000000140262540(D2UnitStrc*);   // 0x0000000140262540
static __forceinline void Call_sub_0000000140262540(UNIT* a0) { sub_0000000140262540((D2UnitStrc*)a0); }

static __forceinline void SKILLS_GetPassiveState(void* pArg1, int nArg2, int nArg3)
{
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < DataTablesGetNumStates(sub_00000001409F3830((UNIT const*)pArg1)), "nShift >= 0 && nShift < DataTablesGetNumStates(sub_00000001409F3830(hUnit))");
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumStates(sub_00000001409F3830((UNIT const*)pArg1)))
    {
        return;
    }
    sub_0000000140913940(pArg1, nArg2, nArg3);
    Call_sub_0000000140262540((UNIT*)pArg1);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140912270 {
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct Object_140912270;
struct UNIT;
struct Object_140912270
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_140912270* p68;                  // 0x68
};
struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0x70];
    Object_140912270* p90;                  // 0x90
};

static __forceinline void sub_00000001409147C0(unsigned char a0, void* a1) { dbg_1409147C0::sub_00000001409147C0((unsigned char)a0, (dbg_1409147C0::Object_1409147C0*)a1); }
static __forceinline void STATES_ToggleState(void* a0, int a1, int a2) { dbg_1409D1BD0::SKILLS_GetPassiveState((void*)a0, a1, a2); }
unsigned char sub_00000001409F3830(UNIT const*);
D2StatListExStrc* sub_00000001409F4E40(UNIT*);

static __forceinline void sub_0000000140912270(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    D2StatListExStrc* pLocal1 = sub_00000001409F4E40(hUnit);
    if (!pLocal1)
        return;
    if (!(pLocal1->n1C & 2))
        return;
    Object_140912270* pLocal2 = pLocal1->p90;
    while (pLocal2)
    {
        Object_140912270* pLocal3 = pLocal2->p68;
        if (pLocal2->n1C & 4)
        {
            if (pLocal2->n20 != 0)
                STATES_ToggleState(hUnit, pLocal2->n20, 0);
            sub_00000001409147C0(sub_00000001409F3830((UNIT const*)hUnit), pLocal2);
            pLocal3 = pLocal1->p90;
        }
        pLocal2 = pLocal3;
    }
    pLocal1->n1C &= -3;
}
#undef BC_ASSERT
}
namespace dbg_1409F82D0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct Object_1409F82D0;
struct Object_1409F82D0_1;
struct Object_1409F82D0
{
    char _unk0x00[0xC];
    int n0C;                            // 0x0C
};
struct Object_1409F82D0_1
{
    char _unk0x00[0x85];
    unsigned char a85[91];
    unsigned char aE0[1];
};

static __forceinline int sub_0000000140391EC0(UNIT* a0) { return dbg_140391EC0::sub_0000000140391EC0((dbg_140391EC0::UNIT*)a0); }
static __forceinline void sub_0000000140912270(UNIT* a0) { dbg_140912270::sub_0000000140912270((dbg_140912270::UNIT*)a0); }
void sub_00000001409D6380(void*);
unsigned char sub_00000001409F3830(UNIT const*);
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct Room_14006C8A0;
struct Unit_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0*);   // 0x000000014006C8A0
static __forceinline int Call_sub_000000014006C8A0(UNIT* a0, char const* a1, int a2) { return (int)(unsigned long long)sub_000000014006C8A0((Unit_14006C8A0*)a0); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
void sub_00000001409F46B0(void*, int);
void sub_00000001409F4720(UNIT*, int);
struct sub_00000001400D03A0_Object;
void UNITS_SetAnimStartFrame(sub_00000001400D03A0_Object*);   // 0x0000000140238090
static __forceinline void Call_UNITS_SetAnimStartFrame(void* a0) { UNITS_SetAnimStartFrame((sub_00000001400D03A0_Object*)a0); }
struct D2UnitStrc;
void sub_0000000140237A30(D2UnitStrc*);   // 0x0000000140237A30
static __forceinline void Call_sub_0000000140237A30(UNIT* a0) { sub_0000000140237A30((D2UnitStrc*)a0); }
bool sub_00000001409FF140(UNIT*);
struct Unit_14023D4E0;
int HasWeaponCapability(Unit_14023D4E0*);   // 0x000000014023D330
static __forceinline int Call_HasWeaponCapability(UNIT* a0) { return (int)HasWeaponCapability((Unit_14023D4E0*)a0); }
struct D2TxtRecord_0000000140254330;
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned int);   // 0x0000000140254330
static __forceinline void* Call_sub_0000000140254330(unsigned char a0, unsigned int a1) { return (void*)sub_0000000140254330((unsigned char)a0, (unsigned int)a1); }

static __forceinline int UNITS_ChangeAnimMode(void* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(pArg1 && UnitGetType((UNIT*)pArg1) != 5, "hUnit && UnitGetType(hUnit) != UNIT_ROOMTILE");
    if (!pArg1 || UnitGetType((UNIT*)pArg1) == 5)
    {
        return 0;
    }
    Object_1409F82D0* pLocal1 = (Object_1409F82D0*)pArg1;
    bool nLocal2 = pLocal1->n0C != nArg2 || (!UnitGetType((UNIT*)pArg1) && sub_00000001409FF140((UNIT*)pArg1) && nArg2 != 19);
    unsigned char nLocal3 = sub_00000001409F3830((UNIT const*)pArg1);
    if (nLocal2)
    {
        sub_00000001409F46B0(pArg1, 1);
        pLocal1->n0C = nArg2;
        if (UnitGetType((UNIT*)pArg1) == 2)
        {
            Object_1409F82D0_1* pLocal4 = (Object_1409F82D0_1*)Call_sub_0000000140254330(nLocal3, Call_sub_000000014006C8A0((UNIT*)pArg1, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Units\\Units.cpp", 0xA04));
            if (!pLocal4->aE0[UnitGetMode((UNIT const*)pArg1)])
            {
                Call_sub_0000000140237A30((UNIT*)pArg1);
            }
            sub_00000001409F4720((UNIT*)pArg1, pLocal4->a85[UnitGetMode((UNIT const*)pArg1)]);
        }
        else
        {
            if (!UnitGetType((UNIT*)pArg1) && nArg2 == 5 && sub_0000000140391EC0((UNIT*)pArg1) && Call_HasWeaponCapability((UNIT*)pArg1))
            {
                sub_00000001409D6380(pArg1);
            }
        }
        sub_0000000140912270((UNIT*)pArg1);
        Call_UNITS_SetAnimStartFrame(pArg1);
        return 1;
    }
    else
    {
        if (UnitGetType((UNIT*)pArg1) != 1 || pLocal1->n0C != 1)
        {
            sub_00000001409F46B0(pArg1, 1);
        }
    }
    return 0;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1403A0330 {
struct D2DynamicPathStrc;
struct Object_1403A0330;
struct Object_1409E9F30;
struct UNIT;
struct sub_00000001403A9220_Object;
struct Object_1403A0330
{
    UNIT* p00;                              // 0x00
    unsigned int n08;                       // 0x08
    int n0C;                                // 0x0C
    void* _unk0x10[1];
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
static __forceinline UNIT* UnitGetControl(int a0) { return (UNIT*)dbg_14039CEC0::sub_000000014039CEC0(a0); }
void sub_000000014039D010(void*);
static __forceinline void sub_00000001403A8BE0(void* a0, void* a1) { dbg_1403A8BE0::sub_00000001403A8BE0((dbg_1403A8BE0::Object_140390050_1*)a0, (void*)a1); }
static __forceinline char* sub_00000001403A9220(sub_00000001403A9220_Object* a0) { return (char*)dbg_1403A9220::sub_00000001403A9220((dbg_1403A9220::sub_00000001403A9220_Object*)a0); }
static __forceinline bool sub_00000001404A13E0(void* a0) { return dbg_1404A13E0::sub_00000001404A13E0((dbg_1404A13E0::Object_1404A13E0_1*)a0); }
static __forceinline int sub_00000001409E9F30(Object_1409E9F30* a0) { return dbg_1409E9F30::sub_00000001409E9F30((dbg_1409E9F30::Object_1409E9F30*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
D2DynamicPathStrc* sub_00000001409F41F0(UNIT*);
static __forceinline int UNITS_ChangeAnimMode(UNIT* a0, int a1) { return dbg_1409F82D0::UNITS_ChangeAnimMode((void*)a0, a1); }
static __forceinline void* sub_0000000140A2E750() { return (void*)dbg_140A2E750::sub_0000000140A2E750(); }
void sub_0000000140AD4390(void*);

static __forceinline int sub_00000001403A0330(UNIT* pArg1, int nArg2)
{
    unsigned int nLocal1 = UnitGetMode((UNIT const*)pArg1);
    if (UNITS_ChangeAnimMode(pArg1, nArg2))
    {
        if (!UnitGetType(pArg1))
        {
            sub_000000014039D010(pArg1);
            if (pArg1 == UnitGetControl(sub_0000000140367E00()) && (!sub_00000001404A13E0(pArg1) || !sub_00000001409E9F30((Object_1409E9F30*)sub_00000001409F41F0(pArg1))))
            {
                D2DynamicPathStrc* pLocal2 = sub_00000001409F41F0(pArg1);
                sub_0000000140AD4390(pLocal2);
            }
        }
        char* pLocal3 = sub_00000001403A9220((sub_00000001403A9220_Object*)sub_0000000140A2E750());
        Object_1403A0330 tLocal4;
        tLocal4.p00 = pArg1;
        tLocal4.n08 = nLocal1;
        tLocal4.n0C = nArg2;
        sub_00000001403A8BE0(pLocal3, &tLocal4);
        return 1;
    }
    return 0;
}

}
namespace dbg_14064A810 {
struct UNIT;

static __forceinline int sub_00000001403A0330(void* a0, int a1) { return dbg_1403A0330::sub_00000001403A0330((dbg_1403A0330::UNIT*)a0, a1); }
void sub_00000001409F4720(UNIT*, int);

static __forceinline void sub_000000014064A810(int nArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    UNIT* pLocal1 = pArg2;
    switch (nArg1)
    {
    case 2:
        sub_00000001403A0330(pLocal1, nArg4);
        sub_00000001409F4720(pLocal1, nArg3);
    }
}

}
namespace dbg_14049C1C0 {
#define BC_ASSERT(...) ((void)0)
struct Object_14049C1C0;
struct UNIT;
struct Object_14049C1C0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};
struct UNIT
{
    int dwUnitType;                         // 0x00
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
int sub_00000001400D8320(int, void*, void*, int);   // 0x00000001400D8320
// iblis: differs the debug build's source gives it this prototype
struct D2UnitStrc;
void MONSTER_HandleMonsterCommand(int, D2UnitStrc*, void*, int);   // 0x00000001400BA4F0
static __forceinline void Call_MONSTER_HandleMonsterCommand(int a0, UNIT* a1, void* a2, int a3) { MONSTER_HandleMonsterCommand(a0, (D2UnitStrc*)a1, (void*)a2, a3); }
static __forceinline void sub_000000014064A810(int a0, void* a1, int a2, int a3) { dbg_14064A810::sub_000000014064A810(a0, (dbg_14064A810::UNIT*)a1, a2, a3); }
int sub_00000001400CF410(int, void*, void*);   // 0x00000001400CF410
// iblis: differs the debug build's source gives it this prototype

static __forceinline int sub_000000014049C1C0(int nArg1, UNIT* hUnit, Object_14049C1C0* pArg3, int nArg4, int nArg5)
{
    BC_ASSERT(hUnit);
    UNIT* pLocal1 = hUnit;
    int nLocal2;
    int nLocal3;
    switch (pLocal1->dwUnitType)
    {
    case 0:
        return sub_00000001400D8320(nArg1, hUnit, pArg3, nArg4);
    case 1:
        Call_MONSTER_HandleMonsterCommand(nArg1, pLocal1, pArg3, nArg5);
        return 1;
    case 2:
        sub_00000001400CF410(nArg1, pLocal1, pArg3);
        return 1;
    case 4:
        nLocal3 = sub_0000000140382210(pArg3->p08);
        nLocal2 = sub_0000000140382210(pArg3->p00);
        sub_000000014064A810(nArg1, pLocal1, nLocal2, nLocal3);
        return 1;
    }
    return 1;
}
#undef BC_ASSERT
}
struct Object_1404F7500;
struct Object_1404F7500_1;
struct UNIT;
struct Object_1404F7500_1
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    char _unk0x0C[0x4];
    int n10;                                // 0x10
    char _unk0x14[0x4];
    int n18;                                // 0x18
    char _unk0x1C[0x4];
    int n20;                                // 0x20
    char _unk0x24[0x14];
};
#pragma pack(push, 1)
struct Object_1404F7500
{
    char _unk0x00[0x6];
    unsigned int n06;                       // 0x06
    unsigned char n0A;                      // 0x0A
    unsigned short n0B;                     // 0x0B
    unsigned short n0D;                     // 0x0D
    short n0F;                              // 0x0F
    short n11;                              // 0x11
};
#pragma pack(pop)

static __forceinline int sub_000000014049C1C0(int a0, void* a1, void* a2, int a3, int a4) { return dbg_14049C1C0::sub_000000014049C1C0(a0, (dbg_14049C1C0::UNIT*)a1, (dbg_14049C1C0::Object_14049C1C0*)a2, a3, a4); }
float sub_00000001400B2F80(void*, unsigned short, unsigned short, int, int, int);   // 0x00000001400B2F80
// iblis: differs the debug build's source gives it this prototype
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
#define _wassert(...) ((void)0)

// 0x00000001400E1880
void sub_00000001400E1880(UNIT* pArg1, Object_1404F7500* pArg2)
{
    Object_1404F7500* pLocal1 = pArg2;
    unsigned int nLocal2 = pLocal1->n06;
    unsigned short nLocal3 = pLocal1->n0B;
    unsigned short nLocal4 = pLocal1->n0D;
    (void)(pArg1 || (_wassert((wchar_t const*)L"hSrc", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Game\\SCmd.cpp", 0xBD9), 0));
    if (!pArg1)
        return;
    int nLocal5 = UnitGetType(pArg1);
    if (nLocal5 == 0 || nLocal5 == 1)
        sub_00000001400B2F80(pArg1, pLocal1->n0F, pLocal1->n11, 0, 0, 0);
    Object_1404F7500_1 tLocal6 = {};
    tLocal6.p00 = (void*)(unsigned long long)nLocal2;
    tLocal6.n08 = -1;
    tLocal6.n10 = nLocal3;
    tLocal6.n18 = nLocal4;
    tLocal6.n20 = pLocal1->n0A;
    sub_000000014049C1C0(21, pArg1, &tLocal6, 1, 0);
}
