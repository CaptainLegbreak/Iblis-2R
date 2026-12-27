// The Debug build's source for this function (Iblis-2R-Debug 0x1405510D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140388900 {
#define BC_ASSERT(...) ((void)0)
struct sub_0000000140388900_Object;

struct sub_0000000140388900_UniquePtr
{
    sub_0000000140388900_Object* m_pointer;                   // +0x00

    sub_0000000140388900_Object* operator->() const;
};

__forceinline sub_0000000140388900_Object* sub_0000000140388900_UniquePtr::operator->() const
{
    BC_ASSERT(m_pointer);
    return m_pointer;
}
#undef BC_ASSERT
}
namespace dbg_14036B020 {
struct D2TerrorZoneTableStrc
{
    char _unk0x00[0x5C];
    unsigned char b5C;                                         // +0x5C
};

template <typename T>
struct TerrorZoneUniquePtr
{
    T* m_pointer;

    __forceinline T* operator->() const { return (T*)((dbg_140388900::sub_0000000140388900_UniquePtr*)this)->operator->(); }
};

struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline unsigned char sub_000000014036B020()
{
    return (*(TerrorZoneUniquePtr<D2TerrorZoneTableStrc>*)&g_0000000141D22448)->b5C;
}

}
namespace dbg_1404032B0 {
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000

static __forceinline unsigned char sub_00000001404032B0(int nIndex)
{
    return ((unsigned char*)g_0000000141DDF000)[nIndex];
}

}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140388CA0 {
static __forceinline int sub_0000000140388CA0(unsigned char nValue)
{
    return nValue;
}

}
namespace dbg_140ADF240 {
static __forceinline int sub_0000000140ADF240(int nArg1, int nArg2)
{
    return nArg1 & nArg2;
}

}
namespace dbg_140ADED90 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline unsigned char sub_0000000140388CA0(unsigned char a0) { return (unsigned char)dbg_140388CA0::sub_0000000140388CA0((unsigned char)a0); }
static __forceinline int sub_0000000140ADF240(int a0, int a1) { return dbg_140ADF240::sub_0000000140ADF240(a0, a1); }

static __forceinline bool IsFeatureAvailable(unsigned char nArg1, int nArg2)
{
    int aLocal1[] = { 0, 0, 1, 15 };
    if (sub_0000000140388CA0(nArg1) >= sub_0000000140388CA0(1) && sub_0000000140388CA0(nArg1) <= sub_0000000140388CA0(3))
    {
        return sub_0000000140ADF240(aLocal1[(unsigned int)sub_0000000140388CA0(nArg1)], nArg2) != 0;
    }
    BC_ASSERT_TEXT(!"Invalid game version", "!\"Invalid game version\"");
    return false;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
static __forceinline unsigned char sub_000000014036B020() { return (unsigned char)dbg_14036B020::sub_000000014036B020(); }
static __forceinline unsigned char sub_00000001404032B0(int a0) { return (unsigned char)dbg_1404032B0::sub_00000001404032B0(a0); }
bool UI_HasAdvancedStashRegistrationForItemClass(unsigned int);   // 0x000000014013E600
static __forceinline bool Call_UI_HasAdvancedStashRegistrationForItemClass(int a0) { return (bool)UI_HasAdvancedStashRegistrationForItemClass((unsigned int)a0); }
static __forceinline int UnitGetClassEx(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline bool IsFeatureAvailable(unsigned char a0, int a1) { return dbg_140ADED90::IsFeatureAvailable((unsigned char)a0, a1); }

// 0x000000014013D0D0
bool sub_000000014013D0D0(void* pArg1)
{
    return sub_00000001404032B0(24) && IsFeatureAvailable(sub_000000014036B020(), 2) && Call_UI_HasAdvancedStashRegistrationForItemClass(UnitGetClassEx(pArg1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\InventoryItemManager.cpp", 0x4F8));
}
