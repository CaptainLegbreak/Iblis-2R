// The Debug build's source for this function (Iblis-2R-Debug 0x1435F69B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1435F0750 {
#define BC_ASSERT(...) ((void)0)
enum class casResult : unsigned int
{
    Count = 0x18
};

extern const char* const g_0000000141C2D560[0x18];   // 0x0000000141C2D560

static __forceinline const char* sub_00000001435F0750(casResult code)
{
    BC_ASSERT(code < casResult::Count);
    return g_0000000141C2D560[static_cast<unsigned int>(code)];
}
#undef BC_ASSERT
}
namespace dbg_140FAF2F0 {
static __forceinline int sub_0000000140FAF2F0(void* pArg1)
{
    return 16;
}

}
namespace dbg_1435F0A00 {
struct Object_1435F0A00;
struct Object_1435F0A00
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_0000000140FAF2F0(void* a0) { return dbg_140FAF2F0::sub_0000000140FAF2F0((void*)a0); }
namespace cas {
long long sub_0000000140B4BD10(char*, unsigned long long, unsigned char const*, unsigned long long);   // 0x0000000140B4BD10
}

static __forceinline long long sub_00000001435F0A00(void* dst, unsigned long long dstLen, Object_1435F0A00* key)
{
    return cas::sub_0000000140B4BD10((char*)dst, dstLen, (unsigned char const*)(&key->n00), (unsigned long long)(unsigned int)sub_0000000140FAF2F0(&key->n00));
}

}
namespace dbg_1435FAEE0 {
static __forceinline void* sub_00000001435F0A00(void* a0, void* a1, void* a2) { return (void*)(unsigned long long)dbg_1435F0A00::sub_00000001435F0A00((void*)a0, (unsigned long long)(unsigned long long)a1, (dbg_1435F0A00::Object_1435F0A00*)a2); }

static __forceinline void* sub_00000001435FAEE0(void* pArg1, void* pArg2)
{
    return sub_00000001435F0A00(pArg1, (void*)33, pArg2);
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1435F69B0;
struct Object_1435F69B0_1;
struct Object_1435F69B0_2;
struct Object_1435F69B0_3;
struct Object_1436132D0;
struct Object_1435F69B0_3
{
    char _unk0x00[0x28];
};
struct Object_1435F69B0_2
{
    char _unk0x00[0x28];
};
struct Object_1435F69B0_1
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
};
struct Object_1435F69B0
{
    char _unk0x00[0x28];
    int n28;                                // 0x28
    char _unk0x2C[0x2C];
    unsigned char n58;                      // 0x58
    char _unk0x59[0x9CF];
    Object_1436132D0* pA28;                 // 0xA28
};

static __forceinline void* sub_00000001435F0750(unsigned int a0) { return (void*)dbg_1435F0750::sub_00000001435F0750((dbg_1435F0750::casResult)a0); }

static __forceinline void* sub_00000001435FAEE0(void* a0, void* a1) { return (void*)dbg_1435FAEE0::sub_00000001435FAEE0((void*)a0, (void*)a1); }
int sub_0000000140AEAA30(Object_1436132D0*, void*, long long, int);   // 0x0000000140AEAA30
struct Files_140AECB60;
struct Key_140AD3F10;
struct Span_140AD3F10;
int sub_0000000140AECB60(Files_140AECB60*, Key_140AD3F10 const*, unsigned long long, Span_140AD3F10 const*, bool);   // 0x0000000140AECB60
static __forceinline int Call_sub_0000000140AECB60(void* a0, void* a1, unsigned char a2, void* a3, unsigned char a4) { return (int)sub_0000000140AECB60((Files_140AECB60*)a0, (Key_140AD3F10 const*)a1, (unsigned long long)a2, (Span_140AD3F10 const*)a3, (bool)a4); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AE35E0
int sub_0000000140AE35E0(Object_1435F69B0* container, void* pArg2, Object_1435F69B0_1* pArg3, void* pArg4, void* pArg5, unsigned char nArg6)
{
    BC_ASSERT(casDynamicIsOpen(container));
    BC_ASSERT_TEXT(container->n28 != 2, "container->m_openMode != casDynamicOpenMode::ReadExisting");
    if (pArg3->n08 == 0)
        return 0;
    Object_1436132D0* pLocal1 = container->pA28;
    int nLocal2 = sub_0000000140AEAA30(pLocal1, pArg5, (long long)pArg4, pArg3->n08);
    if (nLocal2 != 0)
    {
        Object_1435F69B0_2 tLocal3;
        sub_00000001435FAEE0(&tLocal3, pArg2);
        LogRelease((char const*)"casc", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\casc\\1.4.28\\src\\dynamic.cpp", 528, (char const*)"Failed to write file data for key '%s' to storage. Error (%u): %s", &tLocal3, nLocal2, sub_00000001435F0750(nLocal2));
        return nLocal2;
    }
    if (nArg6)
        return 0;
    void* pLocal4 = &container->n58;
    nLocal2 = Call_sub_0000000140AECB60(pLocal4, pArg2, 0, pArg3, 1);
    if (nLocal2 != 0)
    {
        Object_1435F69B0_3 tLocal5;
        sub_00000001435FAEE0(&tLocal5, pArg2);
        LogRelease((char const*)"casc", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\casc\\1.4.28\\src\\dynamic.cpp", 546, (char const*)"Failed to update residency for key '%s'. Error (%u): %s", &tLocal5, nLocal2, sub_00000001435F0750(nLocal2));
        return nLocal2;
    }
    return 0;
}
