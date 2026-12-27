// The Debug build's source for this function (Iblis-2R-Debug 0x140726220) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
struct D2AssertSite;
namespace dbg_1404032B0 {
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000

static __forceinline unsigned char sub_00000001404032B0(int nIndex)
{
    return ((unsigned char*)g_0000000141DDF000)[nIndex];
}

}
namespace dbg_140536D40 {
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8

static __forceinline int sub_0000000140536D40()
{
    return g_0000000141DEBBA8;
}

}
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_140A6D450 {
#define BC_ASSERT(...) ((void)0)
enum
{
    DEBUG_MAGIC_TAG = 0x1020304,
};
struct Object_140A6D450;
struct Object_140A6D450
{
    int dwDebugMagicTag;                    // 0x00
    char _unk0x04[0x3C];
    void* p40;                              // 0x40
};

static __forceinline void* INVENTORYGetHandItem(Object_140A6D450* hInventory)
{
    BC_ASSERT(hInventory);
    if (!hInventory)
        return nullptr;
    Object_140A6D450* pInventory = hInventory;
    BC_ASSERT(pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG);
    if (pInventory->dwDebugMagicTag != 0x1020304)
        return nullptr;
    return pInventory->p40;
}
#undef BC_ASSERT
}
namespace dbg_14054CA80 {
struct Object_1409F4B40;
struct Object_140A6D450;
struct UNIT;

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline void* Call_sub_0000000140236970(Object_1409F4B40* a0, void* a1, int a2) { return (void*)sub_0000000140236970((Unit*)a0); }
static __forceinline void* INVENTORYGetHandItem(Object_140A6D450* a0) { return (void*)dbg_140A6D450::INVENTORYGetHandItem((dbg_140A6D450::Object_140A6D450*)a0); }

namespace InventoryItemManager {
static __forceinline void* GetItemInCursor()
{
    void* pLocal1 = Call_sub_000000014006B290(sub_0000000140367E00());
    return pLocal1 ? INVENTORYGetHandItem((Object_140A6D450*)Call_sub_0000000140236970((Object_1409F4B40*)pLocal1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\InventoryItemManager.cpp", 186)) : 0;
}
}

}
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
namespace dbg_140727680 {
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

static __forceinline void sub_0000000140727680(Object_14034D690* pArg1, void* pArg2)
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
namespace dbg_1407273E0 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_0000000140727680(void* a0, void* a1) { dbg_140727680::sub_0000000140727680((dbg_140727680::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_00000001407273E0(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_0000000140727680(pArg1, pArg2);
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
    ;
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
namespace dbg_140727450 {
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
static __forceinline void* sub_00000001407273E0(void* a0, void* a1) { return (void*)dbg_1407273E0::sub_00000001407273E0((dbg_1407273E0::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_00000001407273E0(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_140727930 {
struct Data_140727930
{
    char aData[0x4];
};
struct Object_140727930
{
    Data_140727930 tData;                   // 0x00
    Object_140727930();
};

__forceinline Object_140727930::Object_140727930()
    : tData()
{
}

}
namespace dbg_140728750 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void* sub_0000000140728750(void* pArg1, unsigned long long nArg2, unsigned char nArg3)
{
    BC_ASSERT_ARGS(nArg2 < 16, "pos < N", "pos", sub_0000000140334FE0, nArg2, 16);
    unsigned long long nLocal1 = nArg2 / 32;
    int nLocal2 = 1 << nArg2 % 32;
    if (nArg3)
    {
        ((int*)pArg1)[nLocal1] |= nLocal2;
    }
    else
    {
        ((int*)pArg1)[nLocal1] &= ~nLocal2;
    }
    return pArg1;
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140A6E210 {
#define BC_VERIFY_VALUE(expr, text) ((bool)(expr))
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct VerifySite { const char* szFile; int nLine; const char* szMessage; const char* szTitle; const char* szExpression; unsigned char nKind; };

struct Object_140A74310;
struct Object_140A74310_1;
struct Object_140A74310_3;
struct Object_140A6E210;
struct Object_140A6E210_1;
struct Object_140A6E210
{
    int n00;                            // 0x00
};
struct Object_140A6E210_1
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};

extern char g_BeltGridInfo[];   // 0x00000001418A6938
// iblis: differs the debug build's source gives it this type
struct Grid;
struct Inventory;
struct Info;
Grid* INVENTORY_GetGrid(Inventory*, unsigned long long, Info const*);   // 0x000000014023E110
static __forceinline void* Call_INVENTORY_GetGrid(Object_140A74310* a0, Object_140A74310_1* a1, Object_140A74310_3* a2) { return (void*)INVENTORY_GetGrid((Inventory*)a0, (unsigned long long)(unsigned long long)a1, (Info const*)a2); }

static __forceinline void* sub_0000000140A6E210(void* hInventory, int nArg2)
{
    BC_ASSERT_TEXT(hInventory, "hInventory");
    if (!hInventory)
    {
        return 0;
    }
    Object_140A6E210* pLocal1 = (Object_140A6E210*)hInventory;
    BC_ASSERT_TEXT(pLocal1->n00 == 0x1020304, "pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG");
    if (pLocal1->n00 != 0x1020304)
    {
        return 0;
    }
    Object_140A6E210_1* pLocal2 = (Object_140A6E210_1*)Call_INVENTORY_GetGrid((Object_140A74310*)pLocal1, (Object_140A74310_1*)1, (Object_140A74310_3*)g_BeltGridInfo);
    if (!pLocal2)
    {
        return 0;
    }
    if (BC_VERIFY_VALUE(nArg2 >= 0 && nArg2 < 16, "slot >= 0 && slot < MAX_INV_BELT_SLOTS"))
    {
        return (void*)((long long*)pLocal2->p18)[nArg2];
    }
    else
    {
        return 0;
    }
}
#undef BC_VERIFY_VALUE
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140726140 {
#define BC_VERIFIED_MESSAGE(expr, text, message) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
bool sub_0000000140727450(D2AssertSite*, const char*, ...);
struct VerifySiteMessage
{
    const char* szFile;
    int nLine;
    const char* szMessage;
    const char* szTitle;
    const char* szExpression;
    unsigned char nKind;
};

enum
{
    INV_BELT_COLUMNS = 4,
};
struct D2InventoryStrc;
struct Object_140726140;
struct UNIT;
struct Object_140726140
{
    char _unk0x00[0x6A4];
    int n6A4;                               // 0x6A4
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
static __forceinline void* sub_0000000140727930(void* a0) { return (void*)new (Rel_Place(), (void*)a0) dbg_140727930::Object_140727930(); }
static __forceinline void* sub_0000000140728750(void* a0, void* a1, unsigned char a2) { return (void*)dbg_140728750::sub_0000000140728750((void*)a0, (unsigned long long)(unsigned long long)a1, (unsigned char)a2); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
static __forceinline void* sub_0000000140A6E210(void* a0, int a1) { return (void*)dbg_140A6E210::sub_0000000140A6E210((void*)a0, a1); }

static __forceinline void* sub_0000000140726140(Object_140726140* pArg1, int* pArg2, int column)
{
    int nLocal1;
    sub_0000000140727930(&nLocal1);
    if (BC_VERIFIED_MESSAGE(column >= 0 && column < INV_BELT_COLUMNS, "column >= 0 && column < INV_BELT_COLUMNS", "Belt column out of range"))
    {
        for (int nLocal2 = column; nLocal2 < pArg1->n6A4; nLocal2 += 4)
        {
            if (!sub_0000000140A6E210(Call_sub_0000000140236970(Call_sub_000000014006B290(sub_0000000140367E00()), (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\BeltWidget.cpp", 0x401), nLocal2))
                sub_0000000140728750(&nLocal1, (void*)(long long)nLocal2, 1);
        }
    }
    *pArg2 = nLocal1;
    return pArg2;
}
#undef BC_VERIFIED_MESSAGE
#undef BC_ASSERT
}
namespace dbg_1407286A0 {
static __forceinline bool sub_00000001407286A0(void* pArg1)
{
    unsigned long long nLocal1 = 0;
    for (; nLocal1 < 1; ++nLocal1)
    {
        if (((int*)pArg1)[nLocal1])
        {
            return true;
        }
    }
    return false;
}

}
static __forceinline unsigned char sub_00000001404032B0(int a0) { return (unsigned char)dbg_1404032B0::sub_00000001404032B0(a0); }
void* sub_0000000140133DC0();   // 0x0000000140133DC0
static __forceinline int sub_0000000140536D40() { return dbg_140536D40::sub_0000000140536D40(); }
static __forceinline void* sub_000000014054CA80() { return (void*)dbg_14054CA80::InventoryItemManager::GetItemInCursor(); }
void* sub_000000014019C270(void*, int, unsigned char);   // 0x000000014019C270
static __forceinline void* Call_sub_000000014019C270(void* a0, int a1, unsigned char a2, void* a3) { return sub_000000014019C270(a0, a1, a2); }
static __forceinline void* sub_0000000140726140(void* a0, void* a1, int a2) { return (void*)dbg_140726140::sub_0000000140726140((dbg_140726140::Object_140726140*)a0, (int*)a1, a2); }
static __forceinline bool sub_00000001407286A0(void* a0) { return dbg_1407286A0::sub_00000001407286A0((void*)a0); }

// 0x000000014019C680
bool sub_000000014019C680(void* pArg1)
{
    bool bLocal1 = false;
    void* pLocal2 = sub_0000000140133DC0();
    if (sub_0000000140536D40() != 5 && !sub_000000014054CA80() && !pLocal2 && !sub_00000001404032B0(22))
    {
        for (int nLocal3 = 0; nLocal3 < 4; ++nLocal3)
        {
            int nLocal4;
            if (sub_00000001407286A0(sub_0000000140726140(pArg1, &nLocal4, nLocal3)) && Call_sub_000000014019C270(pArg1, nLocal3, 0, nullptr))
            {
                bLocal1 = true;
                break;
            }
        }
    }
    return bLocal1;
}
