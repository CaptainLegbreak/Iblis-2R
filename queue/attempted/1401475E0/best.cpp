// The Debug build's source for this function (Iblis-2R-Debug 0x1404BAA00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
#include "intrin.h"
#include <intrin.h>
#include <new>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
struct D2AssertSite;
namespace dbg_1404C8A50 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)

struct Element_1403571F0
{
    char aData[0x48];
};
struct Vector_1403571F0
{
    Element_1403571F0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_1403571F0& operator[](unsigned long long n);
};

__forceinline Element_1403571F0& Vector_1403571F0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline bool sub_000000014036B040()
{
    Settings_077F30* pSettings = g_0000000141D22448;
    return pSettings && *((unsigned char*)pSettings + 0x5C) == 1;
}

struct Object_1404BAA00;
struct Object_1404BAA00_1;
struct Object_1404BAA00_2;
struct Object_1404BAA00_3;
struct Object_1404BAA00
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    unsigned short a08[8];
    long long a18[1];
};
struct Object_1404BAA00_1
{
    int n00;                            // 0x00
};
struct Object_1404BAA00_2
{
    int n00;                            // 0x00
};
struct Object_1404BAA00_3
{
    int n00;                            // 0x00
};

struct Class_1404C8A50
{
    __forceinline void* operator[](void* a0) { return (void*)&((dbg_1404C8A50::Vector_1403571F0*)this)->operator[]((unsigned long long)(unsigned long long)a0); }
    void* _unk0x00[1];
};
extern void* g_0000000141D25618;   // 0x0000000141D25618
bool sub_0000000140145E40(unsigned char nMode);   // 0x0000000140145E40
unsigned char sub_00000001401455D0(unsigned char);   // 0x00000001401455D0

// 0x00000001401475E0
bool NPCMENU_ToggleNpcHandler(int nArg1, int nArg2)
{
    if (sub_000000014036B040())
    {
        return false;
    }
    int nLocal1;
    int nLocal2;
    if (nArg2)
    {
        nLocal1 = 0;
        for (; nLocal1 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04; ++nLocal1)
        {
            if ((void*)((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] == (void*)sub_00000001401455D0)
            {
                return true;
            }
        }
        nLocal1 = 0;
        for (; nLocal1 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04; ++nLocal1)
        {
            if ((void*)((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] == (void*)sub_0000000140145E40)
            {
                nLocal2 = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1;
                for (; nLocal2 >= nLocal1; --nLocal2)
                {
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2];
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2];
                }
                Object_1404BAA00_1* pLocal3 = (Object_1404BAA00_1*)(&((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04);
                ++pLocal3->n00;
                ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] = (long long)sub_00000001401455D0;
                ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal1] = 0x1507;
                return true;
            }
        }
        nLocal1 = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1;
        nLocal2 = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1;
        for (; nLocal2 >= nLocal1; --nLocal2)
        {
            ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2];
            ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2];
        }
        Object_1404BAA00_2* pLocal4 = (Object_1404BAA00_2*)(&((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04);
        ++pLocal4->n00;
        ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] = (long long)sub_00000001401455D0;
        ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal1] = 0x1507;
        return true;
    }
    else
    {
        nLocal1 = 0;
        for (; nLocal1 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04; ++nLocal1)
        {
            if ((void*)((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] == (void*)sub_00000001401455D0)
            {
                nLocal2 = nLocal1;
                for (; nLocal2 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1; ++nLocal2)
                {
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2 + 1];
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2 + 1];
                }
                Object_1404BAA00_3* pLocal5 = (Object_1404BAA00_3*)(&((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04);
                --pLocal5->n00;
                break;
            }
        }
        return true;
    }
    return true;
}
