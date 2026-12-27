// The Debug build's source for this function (Iblis-2R-Debug 0x143564810) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1437763E0 {
static __forceinline int sub_00000001437763E0(unsigned char* pArg1, unsigned char* pArg2)
{
    for (;;)
    {
        int nLocal1 = *pArg1;
        ++pArg1;
        int nLocal2 = nLocal1;
        int nLocal3 = *pArg2;
        ++pArg2;
        int nLocal4 = nLocal3;
        if (nLocal2 == 0 || nLocal2 != nLocal4)
            return nLocal2 - nLocal4;
    }
}

}
namespace dbg_140362490 {
struct sub_00000001437763E0_Pair;

static __forceinline int sub_00000001437763E0(sub_00000001437763E0_Pair const* a0, sub_00000001437763E0_Pair const* a1) { return dbg_1437763E0::sub_00000001437763E0((unsigned char*)a0, (unsigned char*)a1); }

static __forceinline bool sub_0000000140362490(void* pArg1, void* pArg2)
{
    return !sub_00000001437763E0((sub_00000001437763E0_Pair const*)pArg1, (sub_00000001437763E0_Pair const*)pArg2);
}

}
namespace dbg_143547230 {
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
namespace dbg_143544970 {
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
static __forceinline void* _AsDynamic(Object_143533210* a0) { return (void*)dbg_143547230::bcString::_AsDynamic((dbg_143547230::Object_143533210*)a0); }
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
namespace dbg_143564BF0 {
struct Object_143564BF0;
struct Object_143564BF0_1;
struct Object_143564BF0_2;
struct Object_143564BF0_3;
struct Object_143564BF0_3
{
    char _unk0x00[0x10];
};
struct Object_143564BF0_1
{
    char _unk0x00[0x10];
};
#pragma pack(push, 1)
struct Object_143564BF0_2
{
    Object_143564BF0_1 t00;                 // 0x00
    int n10;                                // 0x10
    Object_143564BF0_3 t14;                 // 0x14
    int n24;                                // 0x24
    unsigned char n28;                      // 0x28
};
#pragma pack(pop)
#pragma pack(push, 1)
struct Object_143564BF0
{
    Object_143564BF0_1 t00;                 // 0x00
    int n10;                                // 0x10
    Object_143564BF0_3 t14;                 // 0x14
    int n24;                                // 0x24
    void* p28;                              // 0x28
    unsigned char n30;                      // 0x30
    unsigned char n31;                      // 0x31
    char _unk0x32[0x6];
    void* p38;                              // 0x38
};
#pragma pack(pop)

static __forceinline void* sub_0000000143544970(void* a0) { return (void*)dbg_143544970::bcString::Data((dbg_143544970::Object_143544910*)a0); }

static __forceinline void sub_0000000143564BF0(Object_143564BF0_2* pArg1, Object_143564BF0* pArg2)
{
    pArg2->t00 = pArg1->t00;
    pArg2->n10 = pArg1->n10;
    pArg2->t14 = pArg1->t14;
    pArg2->n24 = pArg1->n24;
    pArg2->n30 = 16;
    pArg2->p28 = sub_0000000143544970(&pArg1->n28);
    pArg2->n31 = 0;
    pArg2->p38 = nullptr;
}

}
struct Object_143564810;
struct Object_143564810
{
    char _unk0x00[0x88];
    unsigned char n88;                      // 0x88
    char _unk0x89[0x47];
    unsigned char nD0;                      // 0xD0
    char _unk0xD1[0x47];
    unsigned char n118;                     // 0x118
};

static __forceinline bool sub_0000000140362490(void* a0, void* a1) { return dbg_140362490::sub_0000000140362490((void*)a0, (void*)a1); }
static __forceinline void sub_0000000143564BF0(void* a0, void* a1) { dbg_143564BF0::sub_0000000143564BF0((dbg_143564BF0::Object_143564BF0_2*)a0, (dbg_143564BF0::Object_143564BF0*)a1); }

// 0x0000000140AB9770
unsigned char sub_0000000140AB9770(Object_143564810** pArg1, void* pArg2, void* pArg3)
{
    if (sub_0000000140362490(pArg2, (void*)(".tact:download_manifest" + 6)))
    {
        sub_0000000143564BF0(&(*pArg1)->n88, pArg3);
        return 0;
    }
    else if (sub_0000000140362490(pArg2, (void*)(".tact:install_manifest" + 6)))
    {
        sub_0000000143564BF0(&(*pArg1)->nD0, pArg3);
        return 0;
    }
    else if (sub_0000000140362490(pArg2, (void*)(".tact:size_manifest" + 6)))
    {
        sub_0000000143564BF0(&(*pArg1)->n118, pArg3);
        return 0;
    }
    return 6;
}
