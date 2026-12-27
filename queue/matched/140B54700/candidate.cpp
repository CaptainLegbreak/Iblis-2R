// The Debug build's source for this function (Iblis-2R-Debug 0x1437C6A80) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_140547730 {
struct Object_140547730;
struct Object_140547730_1;
struct Object_140547730
{
    unsigned int n00;                   // 0x00
};
struct Object_140547730_1
{
    unsigned int n00;                   // 0x00
};

static __forceinline void* sub_0000000140547730(Object_140547730* pArg1, Object_140547730_1* pArg2)
{
    void* pLocal1 = pArg1->n00 > pArg2->n00 ? (void*)pArg1 : (void*)pArg2;
    return pLocal1;
}

}
namespace dbg_143532A80 {
namespace bcString { void* Allocator(long long* pArg1); }

static __forceinline void* bcString::Allocator(long long* pArg1)
{
    return (void*)(*pArg1 & 0xFFFFFFFFFFFFFFFE);
}

}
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
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140547730;
struct Object_140547730_1;
struct Object_143533210;
struct Object_1435472B0;
struct Object_1437C6A80;
struct Object_1437C6A80_1;
struct Object_1437C6A80_2;
struct Object_1437C6A80_3;
struct Temp { void* p; };   // eight bytes passed as an object
struct alignas(8) TempA { void* p; };   // the same with an alignment of its own: copied once less
struct Object_1437C6A80
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};
struct Object_1437C6A80_1
{
    void* p00;                              // 0x00
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
};
struct Object_1437C6A80_2
{
    unsigned int n00;                       // 0x00
};
struct Object_1437C6A80_3
{
    void* p00;                              // 0x00
    char _unk0x08[0x4];
    unsigned int n0C;                       // 0x0C
};
struct Interface_1437C6A80
{
    virtual void vf0();
    virtual void* vf1(TempA, int);
};
struct Interface_1437C6A80_1
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

static __forceinline void* sub_0000000140547730(Object_140547730* a0, Object_140547730_1* a1) { return (void*)dbg_140547730::sub_0000000140547730((dbg_140547730::Object_140547730*)a0, (dbg_140547730::Object_140547730_1*)a1); }
namespace bcString {
static __forceinline void* Allocator(long long* a0) { return (void*)dbg_143532A80::bcString::Allocator((long long*)a0); }
}
namespace bcString {
static __forceinline void* _AsDynamic(Object_143533210* a0) { return (void*)dbg_143533210::bcString::_AsDynamic((dbg_143533210::Object_143533210*)a0); }
}
namespace bcString {
static __forceinline bool _IsEmbedded(long long* a0) { return dbg_143533330::bcString::_IsEmbedded((long long*)a0); }
}
namespace bcString {
static __forceinline int _EmbeddedStrLen(Object_1435472B0* a0) { return dbg_1435472B0::bcString::_EmbeddedStrLen((dbg_1435472B0::Object_1435472B0*)a0); }
}
static __forceinline void sub_00000001435488D0(Object_143533210* a0, unsigned int a1) { dbg_1435488D0::sub_00000001435488D0((dbg_1435488D0::Object_143533210*)a0, (unsigned int)a1); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

namespace bcString { void _GrowToSize(Object_1437C6A80* pArg1, unsigned int newSize); }

// 0x0000000140B54700
void bcString::_GrowToSize(Object_1437C6A80* pArg1, unsigned int newSize)
{
    void* data = 0;
    unsigned int size = 0;
    unsigned int capacity = 0;
    if (bcString::_IsEmbedded((long long*)pArg1))
    {
        data = &pArg1->n08;
        size = bcString::_EmbeddedStrLen((Object_1435472B0*)pArg1);
        capacity = 23;
    }
    else
    {
        Object_1437C6A80_1* pLocal4 = (Object_1437C6A80_1*)bcString::_AsDynamic((Object_143533210*)pArg1);
        data = pLocal4->p00;
        size = pLocal4->n08;
        capacity = pLocal4->n0C;
    }
    if (newSize <= capacity)
    {
        return;
    }
    int nLocal5 = capacity + capacity / 2;
    newSize = ((Object_1437C6A80_2*)sub_0000000140547730((Object_140547730*)(&newSize), (Object_140547730_1*)(&nLocal5)))->n00;
    int nLocal6 = 8;
    newSize = ((Object_1437C6A80_2*)sub_0000000140547730((Object_140547730*)(&nLocal6), (Object_140547730_1*)(&newSize)))->n00;
    void* pLocal7 = bcString::Allocator((long long*)pArg1);
    void* mem = ((Interface_1437C6A80*)pLocal7)->vf1(TempA{ (void*)(unsigned long long)(newSize + 1) }, 16);
    BC_ASSERT_TEXT(mem, "mem != nullptr");
    memcpy(mem, data, (unsigned long long)size);
    if (!bcString::_IsEmbedded((long long*)pArg1))
    {
        void* pLocal9 = bcString::Allocator((long long*)pArg1);
        ((Interface_1437C6A80_1*)pLocal9)->vf4(data);
    }
    Object_1437C6A80_3* pLocal10 = (Object_1437C6A80_3*)bcString::_AsDynamic((Object_143533210*)pArg1);
    pLocal10->n0C = newSize;
    pLocal10->p00 = mem;
    sub_00000001435488D0((Object_143533210*)pArg1, size);
}
