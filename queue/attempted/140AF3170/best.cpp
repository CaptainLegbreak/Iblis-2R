// The Debug build's source for this function (Iblis-2R-Debug 0x1436395E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14041A880 {
static __forceinline void sub_000000014041A880(void* pArg1)
{
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1436395E0;
struct Object_1436395E0
{
    char _unk0x00[0x7];
    unsigned char n07;                  // 0x07
};

static __forceinline void sub_000000014041A880(void* a0) { dbg_14041A880::sub_000000014041A880((void*)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))
extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long strlen(const char*);

// 0x0000000140AF3170
int sub_0000000140AF3170(Object_1436395E0* pArg1, unsigned int nArg2, void* pArg3)
{
    BC_ASSERT_TEXT(nArg2 >= 256, "dstLen >= casShmemLockNameSize");
    if (false)
    {
        sub_000000014041A880(&nArg2);
    }
    unsigned int nLocal1 = (unsigned int)strlen((const char*)pArg3);
    int nLocal2 = 255;
    unsigned char aLocal5[] = { 71, 108, 111, 98, 97, 108, 92, 0 };
    int nLocal3 = 7;
    unsigned int nLocal4 = nLocal1 + 7;
    if (nLocal4 > 255)
    {
        LogRelease("casc", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\casc\\1.4.28\\src\\dynamic\\shmem_control_block.cpp", 50, "Container path '%s' is too long to support.", pArg3);
        return 19;
    }
    memcpy(pArg1, aLocal5, 7);
    memcpy(&pArg1->n07, pArg3, (unsigned long long)nLocal1);
    ((unsigned char*)pArg1)[nLocal4] = 0;
    return 0;
}
