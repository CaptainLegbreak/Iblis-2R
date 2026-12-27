// The Debug build's source for this function (Iblis-2R-Debug 0x143597990) with the calls the Release build inlines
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
namespace dbg_143547170 {
static __forceinline int sub_0000000143547170(char* pThis)
{
    return *(int*)(pThis + 16);
}

}
namespace dbg_14359AFA0 {
static __forceinline long long sub_000000014359AFA0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14359AFC0 {
static __forceinline long long sub_000000014359AFC0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14359B020 {
struct Object_14309B350;
struct Object_14309B350
{
    char _unk0x00[0x1C];
    bool b1C;                               // 0x1C
};

static __forceinline bool sub_000000014359B020(Object_14309B350* pArg1)
{
    return pArg1->b1C;
}

}
namespace dbg_1435DC9B0 {
static __forceinline bool sub_00000001435DC9B0(unsigned int nArg1)
{
    unsigned char nLocal1 = 1;
    if (nArg1 > 0x1000000)
        nLocal1 = 4;
    else if (nArg1 > 0x10000)
        nLocal1 = 3;
    else if (nArg1 > 256)
        nLocal1 = 2;
    return *(bool*)&nLocal1;
}

}
enum class E8 : unsigned char {};
struct Object_1434DC4C0_1;
struct Object_143544910;
struct Object_143599210_3;
struct Object_143599210_4;
struct Object_143597990;
struct Object_143597990_1;
struct Object_143597990_2;
struct Object_143597990_3;
struct Object_143597990
{
    unsigned char n00;                  // 0x00
    char _unk0x01[0x17];
    unsigned char n18;                  // 0x18
    char _unk0x19[0x17];
    unsigned char n30;                  // 0x30
    char _unk0x31[0x17];
    unsigned char n48;                  // 0x48
    char _unk0x49[0x17];
    unsigned char n60;                  // 0x60
    char _unk0x61[0x17];
    unsigned char n78;                  // 0x78
};
struct Object_143597990_1
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
    char _unk0x10[0x20];
    unsigned char n30;                  // 0x30
    char _unk0x31[0x2F];
    unsigned char n60;                  // 0x60
    char _unk0x61[0x5F];
    unsigned char nC0;                  // 0xC0
    char _unk0xC1[0x7];
    unsigned char nC8;                  // 0xC8
    char _unk0xC9[0x1F];
    unsigned char nE8;                  // 0xE8
    char _unk0xE9[0x5F];
    unsigned char n148;                 // 0x148
    char _unk0x149[0x7];
    unsigned char n150;                 // 0x150
};
struct Object_143597990_2
{
    int n00;                            // 0x00
};
struct Object_143597990_3
{
    unsigned long long n00;             // 0x00
};

namespace bcString {
static __forceinline void* Data(Object_143544910* a0) { return (void*)dbg_143544910::bcString::Data((dbg_143544910::Object_143544910*)a0); }
}
static __forceinline int sub_0000000143547170(void* a0) { return dbg_143547170::sub_0000000143547170((char*)a0); }
unsigned char sub_0000000140AC8290(void*, void*, Object_143599210_3*, Object_143599210_4*, int, Object_1434DC4C0_1*, unsigned char, void*);   // 0x0000000140AC8290
static __forceinline void* sub_000000014359AFA0(void* a0) { return (void*)(unsigned long long)dbg_14359AFA0::sub_000000014359AFA0((char*)a0); }
static __forceinline void* sub_000000014359AFC0(void* a0) { return (void*)(unsigned long long)dbg_14359AFC0::sub_000000014359AFC0((char*)a0); }
static __forceinline bool sub_000000014359B020(void* a0) { return dbg_14359B020::sub_000000014359B020((dbg_14359B020::Object_14309B350*)a0); }
static __forceinline bool sub_00000001435DC9B0(unsigned int a0) { return dbg_1435DC9B0::sub_00000001435DC9B0((unsigned int)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AC8DE0
bool sub_0000000140AC8DE0(Object_143597990_1* pArg1, Object_143597990* pArg2, unsigned char nArg3)
{
    void* pLocal1 = nArg3 ? sub_000000014359AFA0(&pArg2->n30) : sub_000000014359AFA0(&pArg2->n00);
    void* pLocal2 = nArg3 ? sub_000000014359AFC0(&pArg2->n48) : sub_000000014359AFC0(&pArg2->n18);
    int nLocal3 = nArg3 ? sub_0000000143547170(&pArg2->n30) : sub_0000000143547170(&pArg2->n00);
    void* pLocal4 = nArg3 ? (void*)(&pArg2->n78) : (void*)(&pArg2->n60);
    void* pLocal5 = pLocal4;
    void* pLocal6 = nArg3 ? (void*)(&pArg1->nE8) : (void*)(&pArg1->n60);
    void* pLocal7 = pLocal6;
    void* pLocal8 = nArg3 ? (void*)(&pArg1->n150) : (void*)(&pArg1->nC8);
    Object_143597990_2* pLocal9 = (Object_143597990_2*)pLocal8;
    void* pLocal10 = nArg3 ? (void*)(&pArg1->n148) : (void*)(&pArg1->nC0);
    Object_143597990_3* pLocal11 = (Object_143597990_3*)pLocal10;
    E8 nLocal12 = (E8)sub_0000000140AC8290(pArg1->p08, bcString::Data((Object_143544910*)(&pArg1->n30)), (Object_143599210_3*)pLocal1, (Object_143599210_4*)pLocal2, nLocal3, (Object_1434DC4C0_1*)pLocal5, nArg3, pLocal7);
    if (nLocal12 != E8())
    {
        if (true)
        {
            LogRelease("tact", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index_set.cpp", 509, "Failed to initialize CDN archived %s group index.", nArg3 ? (void*)"patch" : (void*)"file");
        }
        return *(bool*)&nLocal12;
    }
    unsigned int nLocal13 = sub_000000014359B020(pLocal7);
    unsigned int nLocal14 = sub_00000001435DC9B0(nLocal3);
    if (nLocal14 >= nLocal13)
    {
        if (true)
        {
            LogRelease("tact", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index_set.cpp", 517, "Invalid offset sizes in CDN archived %s group.", nArg3 ? (void*)"patch" : (void*)"file");
        }
        return true;
    }
    pLocal9->n00 = nLocal13 - nLocal14;
    pLocal11->n00 = (1ULL << (pLocal9->n00 << 3)) - 1;
    return false;
}
