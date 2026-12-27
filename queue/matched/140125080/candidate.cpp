// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140122F80
{

struct sub_00000001407B2D20_Pipe;
void* sub_0000000140098FB0();   // 0x0000000140098FB0
// iblis: differs only passed on to 0x1407B2D20 here, so the setting type is not needed
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the caller tests the int it returns
struct Flag_1400932B0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

namespace
{
// The verified lookup, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
__declspec(noinline) unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
}

struct Settings_077F30
{
    char aUnk00[0x5C];
    unsigned char nMode;   // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

// 0x0000000140122F80
static __declspec(noinline) int sub_0000000140122F80()
{
    bool bReady = sub_00000001407B2D20(static_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140098FB0())) != 0;
    Settings_077F30* pState = g_0000000141D22448;
    if (pState && pState->nMode == 1)
        return 0;
    if (!sub_00000001400932B0(static_cast<const Map_1400932B0*>(g_0000000141E076B0), 0xF2D7CF8E9CC08212ull) || !bReady)
        return 0;
    return 0x10;
}

__forceinline int Call()
{
    return sub_0000000140122F80();
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1404D2370) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
    return 0;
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
namespace dbg_1404D2760 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1404D2760;
struct Object_1404D2760_1;
struct Object_1404D2760
{
    int _unk0x00[7];
};
struct Object_1404D2760_1
{
    int _unk0x00[7];
};

extern char g_0000000149D5FA60[];   // 0x0000000141D230B0
// iblis: differs the debug build's source gives it this type
extern char g_0000000149D5FC70[];   // 0x0000000141D23270
// iblis: differs the debug build's source gives it this type
static __forceinline bool sub_0000000140336790() { return dbg_140336790::sub_0000000140336790(); }
static __forceinline int Ask_sub_0000000140122F80() { return (int)::Known_140122F80::Call(); }

static __forceinline void* sub_00000001404D2760(int nArg1)
{
    BC_ASSERT_TEXT(nArg1 >= 0 && nArg1 < 16, "index >= 0 && index < MAX_HOTKEYS");
    if (sub_0000000140336790())
    {
        return (Object_1404D2760*)g_0000000149D5FC70 + (nArg1 + Ask_sub_0000000140122F80());
    }
    return (Object_1404D2760_1*)g_0000000149D5FA60 + nArg1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1404D3EE0 {
struct Object_1404D3EE0;
struct Object_1404D3EE0_1;
struct Object_1404D3EE0_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
};
struct Object_1404D3EE0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
};

static __forceinline bool sub_00000001404D3EE0(Object_1404D3EE0* pArg1, Object_1404D3EE0_1* pArg2)
{
    return pArg1->n00 == pArg2->n00 && pArg1->n04 == pArg2->n04 && pArg1->n08 == pArg2->n08;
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
struct Object_1404D3EE0;
struct Object_1404D3EE0_1;
struct Object_1404D2370;
struct Object_1404D2370
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
    unsigned char _unk0x09;
    unsigned short _unk0x0A;
    unsigned char n0C;                  // 0x0C
    unsigned char _unk0x0D;
    unsigned short _unk0x0E;
    void* _unk0x10[2];
};

static __forceinline bool sub_0000000140336790() { return dbg_140336790::sub_0000000140336790(); }
static __forceinline void* sub_00000001404D2760(int a0) { return (void*)dbg_1404D2760::sub_00000001404D2760(a0); }
static __forceinline bool sub_00000001404D3EE0(Object_1404D3EE0* a0, Object_1404D3EE0_1* a1) { return dbg_1404D3EE0::sub_00000001404D3EE0((dbg_1404D3EE0::Object_1404D3EE0*)a0, (dbg_1404D3EE0::Object_1404D3EE0_1*)a1); }
static __forceinline void* sub_0000000140A6A010(void* a0) { return (void*)dbg_140A6A010::sub_0000000140A6A010((dbg_140A6A010::Object_140A6A010*)a0); }

// 0x0000000140125080
int sub_0000000140125080(unsigned char nArg1, int nArg2, int nArg3)
{
    if (nArg2 == -1)
    {
        return -1;
    }
    if (sub_0000000140336790() && (nArg2 == 220 || nArg2 == 219))
    {
        nArg2 = 359;
    }
    int nLocal1 = 0;
    for (; nLocal1 < 16; ++nLocal1)
    {
        void* pLocal2 = sub_00000001404D2760(nLocal1);
        Object_1404D2370 tLocal3;
        tLocal3.n00 = nArg2;
        tLocal3.n04 = nArg3;
        tLocal3.n08 = nArg1;
        sub_0000000140A6A010(&tLocal3.n0C);
        if (sub_00000001404D3EE0((Object_1404D3EE0*)pLocal2, (Object_1404D3EE0_1*)(&tLocal3)))
        {
            return nLocal1;
        }
    }
    return -1;
}
