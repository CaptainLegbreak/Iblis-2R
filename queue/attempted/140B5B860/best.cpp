// The Debug build's source for this function (Iblis-2R-Debug 0x1437EBB80) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143704250 {
#define BC_ASSERT(...) ((void)0)
static __forceinline void* sub_0000000143704250(char* buf)
{
    BC_ASSERT(buf != nullptr);
    char* found = buf;
    for (;;)
    {
        int nLocal2 = *buf;
        ++buf;
        switch (nLocal2)
        {
        case 0:
            return found;
        case 47:
        case 92:
            found = buf;
        }
    }
}
#undef BC_ASSERT
}
namespace dbg_1437042F0 {
struct UNIT;

static __forceinline UNIT* sub_0000000143704250(UNIT* a0) { return (UNIT*)dbg_143704250::sub_0000000143704250((char*)a0); }

static __forceinline UNIT* sub_00000001437042F0(UNIT* pUnit)
{
    return sub_0000000143704250(pUnit);
}

}
struct Object_1437EBB80;
struct Object_1437EBB80
{
    long long _unk0x00[34];
};

static const int g_0000000148277310 = 248;
int sub_00000001414E6E40(char const*, char const*);   // 0x00000001414E6E40
static __forceinline int Call_sub_00000001414E6E40(void* a0, void* a1) { return (int)sub_00000001414E6E40((char const*)a0, (char const*)a1); }
static __forceinline void* sub_00000001437042F0(void* a0) { return (void*)dbg_1437042F0::sub_00000001437042F0((dbg_1437042F0::UNIT*)a0); }
void sub_0000000140B5A200(void*, char*, unsigned int, unsigned int*, unsigned int*);   // 0x0000000140B5A200
static __forceinline void Call_sub_0000000140B5A200(long long a0, void* a1, int a2, int* a3, int* a4) { sub_0000000140B5A200((void*)(unsigned long long)a0, (char*)a1, (unsigned int)a2, (unsigned int*)a3, (unsigned int*)a4); }
struct Context_140B5B2D0;
int sub_0000000140B5B2D0(Context_140B5B2D0*);   // 0x0000000140B5B2D0
static __forceinline int Call_sub_0000000140B5B2D0(void* a0) { return (int)sub_0000000140B5B2D0((Context_140B5B2D0*)a0); }

// 0x0000000140B5B860
int sub_0000000140B5B860(void* context)
{
    unsigned char isLastAddressKernel32 = 0;
    unsigned int maxStackIndex = 100;
    unsigned int i = 0;
    for (; i < 100; ++i)
    {
        int offset;
        Object_1437EBB80 modulePath;
        int section;
        Call_sub_0000000140B5A200(*(long long*)((char*)context + (long long)g_0000000148277310), &modulePath, 260, &section, &offset);
        void* moduleName = sub_00000001437042F0(&modulePath);
        bool isCurrentAddressKernel32 = !Call_sub_00000001414E6E40(moduleName, (void*)"kernel32.dll");
        if (isCurrentAddressKernel32 && !isLastAddressKernel32)
        {
            maxStackIndex = i;
        }
        isLastAddressKernel32 = (unsigned char)isCurrentAddressKernel32;
        if (!Call_sub_0000000140B5B2D0(context))
        {
            break;
        }
    }
    return maxStackIndex;
}
