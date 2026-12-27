// The Debug build's source for this function (Iblis-2R-Debug 0x140C241D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "intrin.h"
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
namespace dbg_140BC3610 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void sub_0000000140BC3610(long long* pArg1, long long nArg2)
{
    BC_ASSERT_TEXT(!(nArg2 & 1), "(uintptr_t(p) & 1) == 0");
    pArg1[0] = nArg2 | 1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140BC1170 {
struct TaggedPointer_1403394C0
{
    unsigned long long aValue[1];           // 0x00

    TaggedPointer_1403394C0();
    __forceinline void Set(void* a0) { dbg_140BC3610::sub_0000000140BC3610((long long*)this, (long long)(unsigned long long)a0); }
};

__forceinline TaggedPointer_1403394C0::TaggedPointer_1403394C0()
{
    Set(nullptr);
}

}
namespace dbg_140BC1200 {
static __forceinline void sub_0000000140BC1170(void* a0) { new (Rel_Place(), (void*)a0) dbg_140BC1170::TaggedPointer_1403394C0(); }

static __forceinline void* sub_0000000140BC1200(void* pThis)
{
    sub_0000000140BC1170(pThis);
    return pThis;
}

}
namespace dbg_140BC1400 {
struct Object_140384E70;
struct Object_140384E70
{
    unsigned char n00;                  // 0x00
};

static __forceinline void sub_0000000140BC1200(void* a0) { dbg_140BC1200::sub_0000000140BC1200((void*)a0); }
struct Zero_140384E70_0 { char a00[40]; };
struct Class_140384E70
{
    Class_140384E70();
    Zero_140384E70_0 m0;
};

__forceinline Class_140384E70::Class_140384E70()
    : m0()
{
    sub_0000000140BC1200(&((Object_140384E70*)this)->n00);
}

}
namespace dbg_140BC30B0 {
struct Object_1414CBC00;
struct Object_1414CBC00
{
    virtual void Slot0(int);
};

static __forceinline void sub_0000000140BC30B0(Object_1414CBC00* pArg1)
{
    pArg1->Slot0(0);
}

}
namespace dbg_140BC34A0 {
static __forceinline bool sub_0000000140BC34A0(void* pArg1)
{
    return (((long long*)pArg1)[0] & 1) != 0;
}

}
namespace dbg_140BC31E0 {
static __forceinline bool sub_0000000140BC34A0(void* a0) { return dbg_140BC34A0::sub_0000000140BC34A0((void*)a0); }

static __forceinline void* sub_0000000140BC31E0(void* pArg1)
{
    return sub_0000000140BC34A0(pArg1) ? (void*)(((long long*)pArg1)[0] & 0xFFFFFFFFFFFFFFFEULL) : pArg1;
}

}
namespace dbg_140BC3480 {
struct UNIT;

static __forceinline UNIT* sub_0000000140BC31E0(UNIT* a0) { return (UNIT*)dbg_140BC31E0::sub_0000000140BC31E0((void*)a0); }

static __forceinline UNIT* sub_0000000140BC3480(UNIT* pUnit)
{
    return sub_0000000140BC31E0(pUnit);
}

}
namespace dbg_140BC3000 {
struct Object_1414CBC00;

static __forceinline void sub_0000000140BC30B0(Object_1414CBC00* a0) { dbg_140BC30B0::sub_0000000140BC30B0((dbg_140BC30B0::Object_1414CBC00*)a0); }
void sub_0000000140BC3110(void*);   // 0x000000014005EF70
// iblis: differs the debug build's source gives it this prototype
static __forceinline void* sub_0000000140BC3480(void* a0) { return (void*)dbg_140BC3480::sub_0000000140BC3480((dbg_140BC3480::UNIT*)a0); }

static __forceinline void sub_0000000140BC3000(void* pArg1)
{
    void* pLocal1 = sub_0000000140BC3480(pArg1);
    if (pLocal1)
    {
        sub_0000000140BC30B0((Object_1414CBC00*)pLocal1);
        sub_0000000140BC3110(pArg1);
    }
}

}
namespace dbg_140BC1820 {
struct UNIT;

static __forceinline UNIT* sub_0000000140BC3000(UNIT* a0) { dbg_140BC3000::sub_0000000140BC3000((void*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140BC1820(UNIT* pUnit)
{
    return sub_0000000140BC3000(pUnit);
}

}
namespace dbg_140BC1840 {
struct UNIT;

static __forceinline UNIT* sub_0000000140BC1820(UNIT* a0) { return (UNIT*)dbg_140BC1820::sub_0000000140BC1820((dbg_140BC1820::UNIT*)a0); }

static __forceinline UNIT* sub_0000000140BC1840(UNIT* pUnit)
{
    return sub_0000000140BC1820(pUnit);
}

}
namespace dbg_140BC1940 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

};

struct List_140AAD6B0
{
    char unk0x00[0x18];

};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_140BC1840::sub_0000000140BC1840((dbg_140BC1840::UNIT*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_140C046A0 {
static __forceinline void* sub_0000000140C046A0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140C002F0 {
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0*, Storage_14006E5A0*);   // 0x000000014006E5A0
static __forceinline void Call_sub_000000014006E5A0(void* a0, void* a1) { sub_000000014006E5A0((Storage_14006E5A0*)a0, (Storage_14006E5A0*)a1); }
static __forceinline void sub_0000000140BC3000(void* a0) { dbg_140BC3000::sub_0000000140BC3000((void*)a0); }
static __forceinline void sub_0000000140C046A0(void* a0) { dbg_140C046A0::sub_0000000140C046A0((void*)a0); }

static __forceinline void sub_0000000140C002F0(void* pArg1, void* pArg2)
{
    if (pArg2 == pArg1)
    {
        sub_0000000140C046A0(pArg1);
        return;
    }
    sub_0000000140BC3000(pArg1);
    Call_sub_000000014006E5A0(pArg1, pArg2);
}

}
namespace dbg_140C02940 {
static __forceinline bool sub_0000000140C002F0(void* a0, void* a1) { dbg_140C002F0::sub_0000000140C002F0((void*)a0, (void*)a1); return (bool)0; }

static __forceinline bool sub_0000000140C02940(void* pArg1, void* pArg2)
{
    return sub_0000000140C002F0(pArg1, pArg2);
}

}
namespace dbg_140C2E120 {
struct Object_1403B0120;
struct Object_1403B0120_1;
struct Object_1403B0120_1
{
    unsigned char n00;                      // 0x00
};
struct Object_1403B0120
{
    unsigned char n00;                      // 0x00
};

static __forceinline void* sub_0000000140C02940(void* a0, void* a1) { return (void*)(unsigned long long)dbg_140C02940::sub_0000000140C02940((void*)a0, (void*)a1); }

static __forceinline void* sub_0000000140C2E120(Object_1403B0120* pArg1, Object_1403B0120_1* pArg2)
{
    sub_0000000140C02940(&pArg1->n00, &pArg2->n00);
    return pArg1;
}

}
struct Object_140C241D0;
struct Object_140C241D0_1;
struct Object_140C241D0_1
{
    char _unk0x00[0x158];
    unsigned char n158;                     // 0x158
};
struct Object_140C241D0
{
    char _unk0x00[0x28];
};

static __forceinline void* sub_0000000140BC1400(void* a0) { return (void*)new (Rel_Place(), (void*)a0) dbg_140BC1400::Class_140384E70(); }
static __forceinline void sub_0000000140BC1940(void* a0) { ((dbg_140BC1940::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
static __forceinline void* sub_0000000140C2E120(void* a0, void* a1) { return (void*)dbg_140C2E120::sub_0000000140C2E120((dbg_140C2E120::Object_1403B0120*)a0, (dbg_140C2E120::Object_1403B0120_1*)a1); }
int Trigger(void*, int, void*, void*, void*, void*);   // 0x000000014037E0C0
// iblis: differs the debug build's source gives it this prototype

// 0x0000000140352D10
int sub_0000000140352D10(void* pArg1, int nArg2, void* pArg3, void* pArg4, Object_140C241D0_1* pArg5)
{
    Object_140C241D0 tLocal1;
    sub_0000000140BC1400(&tLocal1);
    if (pArg5)
        sub_0000000140C2E120(&tLocal1, &pArg5->n158);
    int nLocal2 = Trigger(pArg1, nArg2, pArg3, pArg4, pArg5, &tLocal1);
    sub_0000000140BC1940(&tLocal1);
    return nLocal2;
}
