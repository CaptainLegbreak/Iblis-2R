// The Debug build's source for this function (Iblis-2R-Debug 0x143597DB0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143533210 {
struct Object_143533210;
struct Object_143533210
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

namespace bcString { void* _AsDynamic(Object_143533210* pArg1); }

static __forceinline void* bcString::_AsDynamic(Object_143533210* pArg1)
{
    void* dyn = &pArg1->n08;
    return dyn;
}

}
namespace dbg_143533330 {
namespace bcString { bool _IsEmbedded(long long* pArg1); }

static __forceinline bool bcString::_IsEmbedded(long long* pArg1)
{
    return (*pArg1 & 1) == 1;
}

}
namespace dbg_143544910 {
struct Object_143533210;
struct Object_143544910;
struct Object_143544910_1;
struct Object_143544910
{
    char _unk0x00[0x8];
    unsigned char n08;                  // 0x08
};
struct Object_143544910_1
{
    void* p00;                          // 0x00
};

namespace bcString {
static __forceinline void* _AsDynamic(Object_143533210* a0) { return (void*)dbg_143533210::bcString::_AsDynamic((dbg_143533210::Object_143533210*)a0); }
}
namespace bcString {
static __forceinline bool _IsEmbedded(long long* a0) { return dbg_143533330::bcString::_IsEmbedded((long long*)a0); }
}

namespace bcString { void* Data(Object_143544910* pArg1); }

static __forceinline void* bcString::Data(Object_143544910* pArg1)
{
    return bcString::_IsEmbedded((long long*)pArg1) ? &pArg1->n08 : ((Object_143544910_1*)bcString::_AsDynamic((Object_143533210*)pArg1))->p00;
}

}
namespace dbg_14359B000 {
struct Object_14359B000;
struct Object_14359B000
{
    char _unk0x00[0x1E];
    bool b1E;                               // 0x1E
};

static __forceinline bool sub_000000014359B000(Object_14359B000* pArg1)
{
    return pArg1->b1E;
}

}
enum class Byte : unsigned char {};
struct Object_143597DB0;
struct Object_143597DB0_1;
struct Object_143597DB0_2;
struct Object_14359B000;
struct Object_143597DB0_2
{
    char _unk0x00[0x2A8];
    unsigned char n2A8;                     // 0x2A8
};
struct Object_143597DB0_1
{
    char _unk0x00[0x8];
    Object_143597DB0_2* p08;                // 0x08
    char _unk0x10[0x20];
    unsigned char n30;                      // 0x30
    char _unk0x31[0x13F];
    unsigned char n170;                     // 0x170
    char _unk0x171[0x5F];
    unsigned char n1D0;                     // 0x1D0
};
struct Object_143597DB0
{
    char _unk0x00[0x90];
    unsigned char n90;                      // 0x90
    char _unk0x91[0xF];
    int nA0;                                // 0xA0
    char _unk0xA4[0x4];
    unsigned char nA8;                      // 0xA8
    char _unk0xA9[0xF];
    int nB8;                                // 0xB8
};

struct Callback_B2CA70;
void sub_0000000140AB29D0(Callback_B2CA70*, char const*, void*, float);   // 0x0000000140AB29D0
static __forceinline void Call_sub_0000000140AB29D0(void* a0, void* a1, void* a2, float a3) { sub_0000000140AB29D0((Callback_B2CA70*)a0, (char const*)a1, (void*)a2, a3); }
namespace bcString {
static __forceinline void* Data(void* a0) { return (void*)dbg_143544910::bcString::Data((dbg_143544910::Object_143544910*)a0); }
}
bool sub_0000000140AC80C0(void*, void*, void*, void*, int, unsigned char);   // 0x0000000140AC80C0
static __forceinline bool sub_000000014359B000(Object_14359B000* a0) { return dbg_14359B000::sub_000000014359B000((dbg_14359B000::Object_14359B000*)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AC8F90
bool sub_0000000140AC8F90(Object_143597DB0_1* pArg1, Object_143597DB0* pArg2, unsigned char nArg3)
{
    void* pLocal1 = nArg3 ? &pArg2->nA8 : &pArg2->n90;
    void* pLocal2 = pLocal1;
    int nLocal3 = nArg3 ? pArg2->nB8 : pArg2->nA0;
    Object_14359B000* pLocal4 = (Object_14359B000*)(nArg3 ? &pArg1->n1D0 : &pArg1->n170);
    Object_14359B000* pLocal5 = pLocal4;
    bool bLocal6 = sub_0000000140AC80C0(pLocal5, pArg1->p08, bcString::Data(&pArg1->n30), pLocal2, nLocal3, nArg3);
    if (Byte(bLocal6) != Byte(0))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index_set.cpp", 542, (char const*)"Failed to initialize CDN loose %s index.", nArg3 ? (void*)"patch" : (void*)"file");
        return bLocal6;
    }
    if ((unsigned long long)sub_000000014359B000(pLocal5) != 16)
    {
        if (nArg3)
            Call_sub_0000000140AB29D0(&pArg1->p08->n2A8, (void*)"cdn_index_set.truncated_loose_patch_keys", (void*)1, 1.0f);
        else
            Call_sub_0000000140AB29D0(&pArg1->p08->n2A8, (void*)"cdn_index_set.truncated_loose_file_keys", (void*)1, 1.0f);
        if (0 != 1)
            LogRelease((char const*)"tact", 3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index_set.cpp", 555, (char const*)"Loose %s CDN index keys are truncated, downloading may fail.", nArg3 ? (void*)"patch" : (void*)"file");
    }
    return false;
}
