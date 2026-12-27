// The Debug build's source for this function (Iblis-2R-Debug 0x140A8FAD0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
namespace dbg_1403A7050 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_1403A7050
{
    char aData[0x1FC];
};
struct Vector_1403A7050
{
    Element_1403A7050* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_1403A7050& operator[](unsigned long long n);
};

__forceinline Element_1403A7050& Vector_1403A7050::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_140AB66D0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline unsigned short sub_0000000140AB66D0(long long nArg1)
{
    unsigned short nLocal1 = (unsigned short)nArg1;
    BC_ASSERT_TEXT((long long)(short)nLocal1 == nArg1 && sub_00000001409852A0((short*)(&nLocal1)) == sub_00000001403823D0(&nArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct Element_1403A7050;
struct Object_140A8FAD0;
struct Object_140A8FAD0_1;
struct Object_140A8FAD0_2;
struct Object_140A8FAD0
{
    char _unk0x00[0x32];
    unsigned short n32;                 // 0x32
    char _unk0x34[0x34];
    short n68;                          // 0x68
    short n6A;                          // 0x6A
    short n6C;                          // 0x6C
    unsigned short n6E;                 // 0x6E
};
struct Object_140A8FAD0_1
{
    char _unk0x00[0xF58];
    unsigned char nF58;                 // 0xF58
};
struct Object_140A8FAD0_2
{
    char _unk0x00[0xC];
    unsigned int n0C;                   // 0x0C
};

struct Vector_1403A7050
{
    __forceinline Element_1403A7050& operator[](unsigned long long a0) { return *(Element_1403A7050*)&((dbg_1403A7050::Vector_1403A7050*)this)->operator[]((unsigned long long)a0); }
    void* _unk0x00[1];
};
static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline unsigned short sub_0000000140AB66D0(long long a0) { return (unsigned short)dbg_140AB66D0::sub_0000000140AB66D0((long long)a0); }
struct Unit;
void* sub_00000001402A4F80(Unit*, int, int, int, void*, unsigned char);   // 0x00000001402A4F80
static __forceinline void* Call_sub_00000001402A4F80(void* a0, int a1, int a2, int a3, void* a4, unsigned char a5) { return (void*)sub_00000001402A4F80((Unit*)a0, a1, a2, a3, (void*)a4, (unsigned char)a5); }

// 0x0000000140265EC0
void sub_0000000140265EC0(unsigned char nArg1, unsigned long long nArg2)
{
    Object_140A8FAD0_1* pLocal1 = (Object_140A8FAD0_1*)DataTablesGetInstance(nArg1);
    unsigned long long nLocal2 = 0;
    for (; nLocal2 < nArg2; ++nLocal2)
    {
        short nLocal3 = (short)((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[](nLocal2))->n32;
        if (nLocal3 < 0 || (unsigned long long)(long long)nLocal3 >= nArg2)
        {
            ((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[](nLocal2))->n32 = sub_0000000140AB66D0((long long)nLocal2);
            nLocal3 = (short)sub_0000000140AB66D0((long long)nLocal2);
        }
        Object_140A8FAD0_2* pLocal4 = (Object_140A8FAD0_2*)Call_sub_00000001402A4F80(0, nLocal3, 2, 1, 0, nArg1);
        unsigned int nLocal5 = pLocal4->n0C;
        if ((long long)nLocal3 != nLocal2 && ((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[]((long long)nLocal3))->n68 > 0)
        {
            nLocal5 = ((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[](nLocal2))->n68 * nLocal5 / (unsigned int)((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[]((long long)nLocal3))->n68;
        }
        BC_ASSERT(nLocal5 >= 0 && nLocal5 <= 0x7FFF);
        int nLocal6;
        if ((nLocal5 > 0 ? nLocal5 : 0) < 0x7FFF)
        {
            nLocal6 = nLocal5 > 0 ? (int)nLocal5 : 0;
        }
        else
        {
            nLocal6 = 0x7FFF;
        }
        ((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[](nLocal2))->n6C = (short)(*(unsigned short*)((char*)&nLocal6 + 0));
        unsigned int nLocal7 = 0;
        if (nLocal2 >= 410)
        {
            pLocal4 = (Object_140A8FAD0_2*)Call_sub_00000001402A4F80(0, nLocal3, 15, 1, 0, nArg1);
            nLocal7 = pLocal4->n0C;
        }
        else
        {
            void* pLocal8 = &pLocal1->nF58;
            nLocal7 = ((Object_140A8FAD0*)&((Vector_1403A7050*)pLocal8)->operator[]((long long)nLocal3))->n6C / 2;
        }
        if ((long long)nLocal3 != nLocal2 && ((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[]((long long)nLocal3))->n6A > 0)
        {
            nLocal7 = ((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[](nLocal2))->n6A * nLocal7 / (unsigned int)((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[]((long long)nLocal3))->n6A;
        }
        BC_ASSERT(nLocal7 >= 0 && nLocal7 <= 0x7FFF);
        int nLocal9;
        if ((nLocal7 > 0 ? nLocal7 : 0) < 0x7FFF)
        {
            nLocal9 = nLocal7 > 0 ? (int)nLocal7 : 0;
        }
        else
        {
            nLocal9 = 0x7FFF;
        }
        ((Object_140A8FAD0*)&((Vector_1403A7050*)(&pLocal1->nF58))->operator[](nLocal2))->n6E = *(unsigned short*)((char*)&nLocal9 + 0);
    }
}
