// The Debug build's source for this function (Iblis-2R-Debug 0x1437C6440) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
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
namespace dbg_1435472B0 {
struct Object_1435472B0;
struct Object_1435472B0
{
    char _unk0x00[0x8];
    unsigned char an08[1];                  // 0x08
};

namespace bcString { int _EmbeddedStrLen(Object_1435472B0* pArg1); }

static __forceinline int bcString::_EmbeddedStrLen(Object_1435472B0* pArg1)
{
    unsigned char unusedCharCount = pArg1->an08[23];
    return 23 - unusedCharCount;
}

}
namespace dbg_1435488D0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_143533210;
struct Object_1435488D0;
struct Object_1435488D0
{
    unsigned char* p00;                     // 0x00
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
};
struct Object_143533210
{
    long long n00;                          // 0x00
};

namespace bcString {
static __forceinline void* _AsDynamic(Object_143533210* a0) { return (void*)dbg_143533210::bcString::_AsDynamic((dbg_143533210::Object_143533210*)a0); }
}

static __forceinline void sub_00000001435488D0(Object_143533210* pArg1, unsigned int nArg2)
{
    pArg1->n00 &= -2;
    Object_1435488D0* pLocal1 = (Object_1435488D0*)bcString::_AsDynamic(pArg1);
    BC_ASSERT_TEXT(nArg2 <= pLocal1->n0C, "size <= d.capacity");
    pLocal1->p00[(unsigned long long)nArg2] = 0;
    pLocal1->n08 = nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_143548980 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_143548980;
struct Object_143548980
{
    void* p00;                          // 0x00
    unsigned char a08[1];
};

static __forceinline void sub_0000000143548980(Object_143548980* pArg1, unsigned int nArg2)
{
    BC_ASSERT_TEXT(nArg2 <= 23, "size <= EmbedSize");
    unsigned char unusedCharCount = (unsigned char)(23 - *(unsigned char*)&nArg2);
    pArg1->p00 = (void*)((long long)pArg1->p00 | 1);
    pArg1->a08[nArg2] = 0;
    pArg1->a08[23] = unusedCharCount;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_143548A30 {
struct Object_143548980;

namespace bcString {
static __forceinline bool _IsEmbedded(long long* a0) { return dbg_143533330::bcString::_IsEmbedded((long long*)a0); }
}
static __forceinline void sub_00000001435488D0(void* a0, unsigned int a1) { dbg_1435488D0::sub_00000001435488D0((dbg_1435488D0::Object_143533210*)a0, (unsigned int)a1); }
static __forceinline void sub_0000000143548980(Object_143548980* a0, unsigned int a1) { dbg_143548980::sub_0000000143548980((dbg_143548980::Object_143548980*)a0, (unsigned int)a1); }

namespace bcString { void _SetSize(void* pArg1, unsigned int size); }

static __forceinline void bcString::_SetSize(void* pArg1, unsigned int size)
{
    if (bcString::_IsEmbedded((long long*)pArg1))
    {
        sub_0000000143548980((Object_143548980*)pArg1, size);
        return;
    }
    sub_00000001435488D0(pArg1, size);
}

}
#define BC_ASSERT(...) ((void)0)
struct Object_143533210;
struct Object_1435472B0;
struct Object_1437C6440;
struct Object_1437C6440
{
    long long data;                         // 0x00
    unsigned int size;                      // 0x08
    unsigned int capacity;                  // 0x0C
};
struct Object_1435472B0
{
    char _unk0x00[0x8];
    unsigned char an08;                     // 0x08
};

namespace bcString {
static __forceinline void* _AsDynamic(Object_143533210* a0) { return (void*)dbg_143533210::bcString::_AsDynamic((dbg_143533210::Object_143533210*)a0); }
}
namespace bcString {
static __forceinline bool _IsEmbedded(long long* a0) { return dbg_143533330::bcString::_IsEmbedded((long long*)a0); }
}
namespace bcString {
static __forceinline int _EmbeddedStrLen(Object_1435472B0* a0) { return dbg_1435472B0::bcString::_EmbeddedStrLen((dbg_1435472B0::Object_1435472B0*)a0); }
}
namespace bcString {
static __forceinline void _SetSize(void* a0, int a1) { dbg_143548A30::bcString::_SetSize((void*)a0, (unsigned int)a1); }
}
namespace bcString {
struct Object_1437C6A80;
void _GrowToSize(Object_1437C6A80*, unsigned int);   // 0x0000000140B54700
static __forceinline void Call__GrowToSize(void* a0, unsigned int a1) { _GrowToSize((Object_1437C6A80*)a0, (unsigned int)a1); }
}

// 0x0000000140B54620
void sub_0000000140B54620(Object_1435472B0* pArg1, unsigned int index, void* pArg3, int count)
{
    long long data = 0;
    unsigned int size = 0;
    unsigned int capacity = 0;
    if (bcString::_IsEmbedded((long long*)pArg1))
    {
        data = (long long)(&pArg1->an08);
        size = bcString::_EmbeddedStrLen(pArg1);
        capacity = 23;
    }
    else
    {
        Object_1437C6440* d = (Object_1437C6440*)bcString::_AsDynamic((Object_143533210*)pArg1);
        data = d->data;
        size = d->size;
        capacity = d->capacity;
    }
    BC_ASSERT(index <= size);
    unsigned int requiredSize = size + count;
    if (requiredSize > capacity)
    {
        bcString::Call__GrowToSize(pArg1, requiredSize);
        data = *(long long*)bcString::_AsDynamic((Object_143533210*)pArg1);
    }
    unsigned int remainingSize = size - index;
    if (remainingSize > 0)
        memcpy((void*)(data + (unsigned long long)index + (unsigned long long)(unsigned int)count), (const void*)(data + (unsigned long long)index), remainingSize);
    memcpy((void*)(data + (unsigned long long)index), pArg3, (unsigned long long)(unsigned int)count);
    bcString::_SetSize(pArg1, size + count);
}
