// The Debug build's source for this function (Iblis-2R-Debug 0x140B879F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstdarg>
#include <cstdlib>
#include "D2Assert.h"
#define D2HALT_() ((void)0)
namespace dbg_1403A9280 {
struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long pLocal1 = ((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(unsigned int*)((char*)&pLocal1 + 4);
    pArg1->n00 = *(unsigned int*)((char*)&pLocal1 + 0);
    return pArg1->n00;
}

}
namespace dbg_140491090 {
struct D2SeedStrc;

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline int sub_0000000140491090(D2SeedStrc* pArg1, int nArg2)
{
    if (nArg2 <= 0)
        return 0;
    if (nArg2 & nArg2 - 1)
        return SEED_RollRandomNumber(pArg1) % nArg2;
    else
        return SEED_RollRandomNumber(pArg1) & nArg2 - 1;
}

}
namespace dbg_14378F6B0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

static __forceinline void LockRead(void* pArg1)
{
    void* pLocal1 = pArg1;
    EnterCriticalSection(pLocal1);
}

}
namespace dbg_14033EAD0 {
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

    __forceinline ~Table_140AAD6B0() noexcept { dbg_14378F6B0::LockRead((void*)this); }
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
namespace dbg_140339D20 {
static __forceinline void sub_000000014033EAD0(void* a0) { ((dbg_14033EAD0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }

static __forceinline void* sub_0000000140339D20(void** pArg1, void* pArg2)
{
    *pArg1 = pArg2;
    sub_000000014033EAD0(pArg2);
    return pArg1;
}

}
namespace dbg_14378F730 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

static __forceinline void LockRead(void* pArg1)
{
    void* pLocal1 = pArg1;
    EnterCriticalSection(pLocal1);
}

}
namespace dbg_14033FE80 {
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

    __forceinline ~Table_140AAD6B0() noexcept { dbg_14378F730::LockRead((void*)this); }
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
namespace dbg_14033A950 {
struct sub_000000014033A950_Object
{
    void* pValue;                                    // +0x00
};

static __forceinline void sub_000000014033FE80(void* a0) { ((dbg_14033FE80::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }

static __forceinline void sub_000000014033A950(sub_000000014033A950_Object* pObject)
{
    sub_000000014033FE80(pObject->pValue);
}

}
namespace dbg_1436EB010 {
int sub_00000001436EB090(long long, long long, short*, long long, long long*, long long*, unsigned int*, int);

static __forceinline int sub_00000001436EB010(long long in, long long n, void* out, long long size, void* produced, void* consumed, void* state, int options)
{
    return sub_00000001436EB090(in, n, (short*)out, size, (long long*)produced, (long long*)consumed, (unsigned int*)state, options);
}

}
namespace dbg_142A0F870 {
int sub_0000000140367AA0(void* p1, void* p2, void* p3, bool bFlag, void* p4);

static __forceinline int _vsnprintf(void* p1, void* p2, void* p3, void* p4)
{
    return (int)sub_0000000140367AA0(p1, p2, p3, false, p4);
}

}
namespace dbg_1437E1BC0 {
int sub_0000000140367AA0(char*, unsigned long long, char const*, void*, char*);

static __forceinline int sub_00000001437E1BC0(void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140367AA0((char*)pArg1, -1, (char const*)pArg2, nullptr, (char*)pArg3);
}

}
namespace dbg_1437DF830 {
struct Object_1437DF830;
struct Object_1437DF830
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_0000000142A0F870(void* a0, void* a1, void* a2, void* a3) { return (int)dbg_142A0F870::_vsnprintf((void*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline int sub_00000001437E1BC0(void* a0, void* a1, void* a2) { return dbg_1437E1BC0::sub_00000001437E1BC0((void*)a0, (void*)a1, (void*)a2); }

static __forceinline unsigned long long InternalVPrintf(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    switch ((long long)pArg2)
    {
    case 2147483647:
        return (long long)sub_00000001437E1BC0(pArg1, pArg3, pArg4);
    case 0:
        return 0;
    default:
    {
        unsigned long long nLocal1 = (long long)sub_0000000142A0F870(pArg1, pArg2, pArg3, pArg4);
        if ((void*)nLocal1 >= pArg2)
        {
            nLocal1 = (unsigned long long)((char*)pArg2 - 1);
            ((Object_1437DF830*)((char*)pArg1 + nLocal1))->n00 = 0;
        }
        return nLocal1;
    }
    }
}

}
namespace dbg_1437DD010 {
#define BC_ASSERT(...) ((void)0)
static __forceinline unsigned long long InternalVPrintf(void* a0, void* a1, void* a2, void* a3) { return (unsigned long long)dbg_1437DF830::InternalVPrintf((void*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline unsigned long SStrVPrintf(char* dest, unsigned long long nCount, const char* format, char* args)
{
    BC_ASSERT(dest);
    BC_ASSERT(format);
    unsigned long long result = InternalVPrintf(dest, (void*)nCount, (void*)format, args);
    BC_ASSERT((result) <= 0x7FFFFFFF);
    return (unsigned long)result;
}
#undef BC_ASSERT
}
namespace dbg_1436E9120 {
struct Object_1436E9120;
struct sub_000000014033A950_Object;
struct Object_1436E9120
{
    char _unk0x00[0x2000];
};

extern char g_000000014B07C210[];
extern char g_000000014B07C220[];
static __forceinline void* sub_0000000140339D20(void* a0, void* a1) { return (void*)dbg_140339D20::sub_0000000140339D20((void**)a0, (void*)a1); }
static __forceinline void sub_000000014033A950(sub_000000014033A950_Object* a0) { dbg_14033A950::sub_000000014033A950((dbg_14033A950::sub_000000014033A950_Object*)a0); }
void* sub_00000001404E2980(void*);
static __forceinline int sub_00000001436EB010(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7) { return dbg_1436EB010::sub_00000001436EB010((long long)(unsigned long long)a0, (long long)(unsigned long long)a1, (void*)a2, (long long)(unsigned long long)a3, (void*)a4, (void*)a5, (void*)a6, a7); }
static __forceinline long long sub_00000001437DD010(char* a0, unsigned long long a1, char const* a2, char* a3) { return (long long)dbg_1437DD010::SStrVPrintf((char*)a0, (unsigned long long)a1, (const char*)a2, (char*)a3); }
extern "C" __declspec(dllimport) void OutputDebugStringW(void*);

static __forceinline void sub_00000001436E9120(void* pArg1, void* pArg2)
{
    void* pLocal1;
    sub_0000000140339D20(&pLocal1, g_000000014B07C210);
    sub_00000001437DD010(g_000000014B07C220, 0x8000, (char const*)pArg1, (char*)pArg2);
    int nLocal2;
    sub_00000001404E2980(&nLocal2);
    long long nLocal3 = 0;
    int nLocal4;
    do
    {
        Object_1436E9120 tLocal5;
        long long nLocal6;
        nLocal4 = sub_00000001436EB010((void*)((long long)g_000000014B07C220 + nLocal3), nullptr, &tLocal5, (void*)0x1000, nullptr, &nLocal6, &nLocal2, 13);
        nLocal3 += nLocal6;
        OutputDebugStringW(&tLocal5);
    } while (nLocal4 == 2);
    sub_000000014033A950((sub_000000014033A950_Object*)(&pLocal1));
}

}
namespace dbg_14033CA50 {
static __forceinline void sub_00000001436E9120(void* a0, void* a1) { dbg_1436E9120::sub_00000001436E9120((void*)a0, (void*)a1); }

static __forceinline void sub_000000014033CA50(void* pArg1, ...)
{
    va_list pLocal1;
    va_start(pLocal1, pArg1);
    sub_00000001436E9120(pArg1, pLocal1);
    va_end(pLocal1);
}

}
namespace dbg_1409A7A00 {
void sub_000000014033CA50(void* pObject);
#define atexit(...) ((void)0)
void sub_0000000145CCA848();
extern char g_0000000145CCA828[];

static __forceinline void sub_00000001409A7A00()
{
    sub_000000014033CA50(g_0000000145CCA828);
    atexit(sub_0000000145CCA848);
}
#undef atexit
}
#define BC_ASSERT_FAIL(text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140B879F0;
struct Owner_1402BC040;
struct Object_140B879F0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct Owner_1402BC040
{
    char _unk0x00[0x2C];
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char _unk0x34[0x1B0];
    unsigned char n1E4;                     // 0x1E4
};

extern Object_140B879F0 g_0000000141644710[];   // 0x0000000141644710
static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline void sub_00000001409A7A00() { dbg_1409A7A00::sub_00000001409A7A00(); }
void sub_00000001409AC000();
void DRLGOUTDOORS_SpawnOutdoorLevelPresetEx(unsigned char, Owner_1402BC040*, int, int, int, int, bool);   // 0x00000001402ABD90
// iblis: differs the debug build's source gives it this prototype

// 0x00000001402B9620
void sub_00000001402B9620(unsigned char nArg1, Owner_1402BC040* pArg2)
{
    if ((pArg2->n2C == 80 ? 1 : 0) == 0)
    {
        D2HALT_();
    }
    if ((pArg2->n30 == 80 ? 1 : 0) == 0)
    {
        D2HALT_();
    }
    int nLocal1 = sub_0000000140491090(&pArg2->n1E4, 8) * 5;
    for (int nLocal2 = 0; nLocal2 < 5; ++nLocal2)
    {
        Object_140B879F0* pLocal3 = &g_0000000141644710[nLocal2 + nLocal1];
        DRLGOUTDOORS_SpawnOutdoorLevelPresetEx(nArg1, pArg2, pLocal3->n08, pLocal3->n0C, pLocal3->n00, pLocal3->n04, false);
    }
}
