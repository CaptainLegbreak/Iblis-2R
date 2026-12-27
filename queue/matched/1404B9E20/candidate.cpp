// The Debug build's source for this function (Iblis-2R-Debug 0x14038E880) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <emmintrin.h>
namespace dbg_140383930 {
static __forceinline void* sub_0000000140383930(float* pArg1, float fArg2)
{
    pArg1[0] = fArg2;
    pArg1[1] = fArg2;
    pArg1[2] = fArg2;
    return pArg1;
}

}
namespace dbg_1403811A0 {
static __forceinline float sub_00000001403811A0(int const* pValue)
{
    float fValue;
    _mm_store_ss(&fValue, _mm_castsi128_ps(_mm_cvtsi32_si128(*pValue)));
    return fValue;
}

}
namespace dbg_14037D550 {
static __forceinline float sub_00000001403811A0(void* a0) { return dbg_1403811A0::sub_00000001403811A0((int const*)a0); }

static __forceinline float sub_000000014037D550(int nArg1)
{
    return sub_00000001403811A0(&nArg1);
}

}
namespace dbg_140390750 {
static __forceinline float sub_000000014037D550(int a0) { return dbg_14037D550::sub_000000014037D550(a0); }

static __forceinline float sub_0000000140390750()
{
    return sub_000000014037D550(0x7F7FFFFF);
}

}
namespace dbg_140390780 {
static __forceinline void* sub_0000000140383930(void* a0, float a1) { return (void*)dbg_140383930::sub_0000000140383930((float*)a0, a1); }
static __forceinline float sub_0000000140390750() { return dbg_140390750::sub_0000000140390750(); }

static __forceinline void* sub_0000000140390780(void* pArg1)
{
    sub_0000000140383930(pArg1, sub_0000000140390750());
    return pArg1;
}

}
namespace dbg_1403907B0 {
static __forceinline float sub_000000014037D550(int a0) { return dbg_14037D550::sub_000000014037D550(a0); }

static __forceinline float sub_00000001403907B0()
{
    return sub_000000014037D550(-8388609);
}

}
namespace dbg_1403907D0 {
static __forceinline void* sub_0000000140383930(void* a0, float a1) { return (void*)dbg_140383930::sub_0000000140383930((float*)a0, a1); }
static __forceinline float sub_00000001403907B0() { return dbg_1403907B0::sub_00000001403907B0(); }

static __forceinline void* sub_00000001403907D0(void* pArg1)
{
    sub_0000000140383930(pArg1, sub_00000001403907B0());
    return pArg1;
}

}
struct Object_14038E880;
struct Object_14038E880_1;
struct Object_14038E880_2;
struct Object_14038E880_2
{
    char _unk0x00[0x10];
};
struct Object_14038E880_1
{
    char _unk0x00[0xC];
};
struct Object_14038E880
{
    char _unk0x00[0x10];
};

static __forceinline void* sub_0000000140390780(void* a0) { return (void*)dbg_140390780::sub_0000000140390780((void*)a0); }
static __forceinline void* sub_00000001403907D0(void* a0) { return (void*)dbg_1403907D0::sub_00000001403907D0((void*)a0); }

// 0x00000001404B9E20
void* sub_00000001404B9E20(Object_14038E880_1* pArg1)
{
    Object_14038E880 tLocal1;
    pArg1[0] = *(Object_14038E880_1*)sub_0000000140390780(&tLocal1);
    Object_14038E880_2 tLocal2;
    pArg1[1] = *(Object_14038E880_1*)sub_00000001403907D0(&tLocal2);
    return pArg1;
}
