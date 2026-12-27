// The Debug build's source for this function (Iblis-2R-Debug 0x140B8EA70) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstdarg>
#include <cstdlib>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
#include "D2Assert.h"
#define D2HALT_() ((void)0)
namespace dbg_14378F6B0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

static __forceinline void LockRead(void* pArg1)
{
    void* pLocal1 = pArg1;
    EnterCriticalSection(pLocal1);
}

}
namespace dbg_14033EAD0 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_14378F6B0::LockRead((void*)this); }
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
namespace dbg_140339D20 {
static __forceinline void sub_000000014033EAD0(void* a0) { ((dbg_14033EAD0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }

static __forceinline void* sub_0000000140339D20(void** pArg1, void* pArg2)
{
    *pArg1 = pArg2;
    sub_000000014033EAD0(pArg2);
    return pArg1;
}

}
namespace dbg_14378F730 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

static __forceinline void LockRead(void* pArg1)
{
    void* pLocal1 = pArg1;
    EnterCriticalSection(pLocal1);
}

}
namespace dbg_14033FE80 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_14378F730::LockRead((void*)this); }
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
namespace dbg_14033A950 {
struct sub_000000014033A950_Object
{
    void* pValue;                                    // +0x00
};

static __forceinline void sub_000000014033FE80(void* a0) { ((dbg_14033FE80::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }

static __forceinline void sub_000000014033A950(sub_000000014033A950_Object* pObject)
{
    sub_000000014033FE80(pObject->pValue);
}

}
namespace dbg_1404E2980 {
static __forceinline void* sub_00000001404E2980(int* pArg1)
{
    *pArg1 &= -16777216;
    *pArg1 &= -50331649;
    *pArg1 &= -201326593;
    *pArg1 &= 0xCFFFFFFF;
    *pArg1 &= 0xBFFFFFFF;
    *pArg1 &= 0x7FFFFFFF;
    return pArg1;
}

}
namespace dbg_1404E3210 {
static __forceinline int sub_00000001404E3210(int nValue)
{
    return nValue;
}

}
namespace dbg_1404E3220 {
static __forceinline int sub_00000001404E3220(int nArg1, int nArg2)
{
    return nArg1 & nArg2;
}

}
namespace dbg_1404E41B0 {
static __forceinline int sub_00000001404E41B0(int nArg1, int nArg2)
{
    return nArg1 | nArg2;
}

}
namespace dbg_1405E4560 {
class sub_00000001405E4560
{
public:
    sub_00000001405E4560(void* pFirst, void* pSecond);

    void* m_pFirst;                 // +0x00
    void* m_pSecond;                // +0x08
};

__forceinline sub_00000001405E4560::sub_00000001405E4560(void* pFirst, void* pSecond)
    : m_pFirst(pFirst), m_pSecond(pSecond)
{
}

}
namespace dbg_1405E4320 {
static __forceinline void* sub_00000001405E4560(void* a0, void* a1, void* a2) { return (void*)new (Rel_Place(), (void*)a0) dbg_1405E4560::sub_00000001405E4560((void*)a1, (void*)a2); }

static __forceinline void* sub_00000001405E4320(void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001405E4560(pArg1, pArg2, pArg3);
    return pArg1;
}

}
namespace dbg_1405E48A0 {
static __forceinline long long sub_00000001405E48A0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140600E00 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_0000000140600E00(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_1405FE8A0 {
static __forceinline void* sub_0000000140600E00(void* a0, void* a1) { return (void*)dbg_140600E00::sub_0000000140600E00((dbg_140600E00::D2Record140B65730Strc*)a0, (void*)a1); }

static __forceinline void* sub_00000001405FE8A0(void* pArg1, void* pArg2)
{
    sub_0000000140600E00(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_1406011B0 {
static __forceinline long long sub_00000001406011B0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1416F12F0 {
class sub_00000001416F12F0
{
public:
    sub_00000001416F12F0(void* pFirst, void* pSecond);

    void* m_pFirst;                 // +0x00
    void* m_pSecond;                // +0x08
};

__forceinline sub_00000001416F12F0::sub_00000001416F12F0(void* pFirst, void* pSecond)
    : m_pFirst(pFirst), m_pSecond(pSecond)
{
}

}
namespace dbg_1416EE7B0 {
static __forceinline void* sub_00000001416F12F0(void* a0, void* a1, void* a2) { return (void*)new (Rel_Place(), (void*)a0) dbg_1416F12F0::sub_00000001416F12F0((void*)a1, (void*)a2); }

static __forceinline void* sub_00000001416EE7B0(void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001416F12F0(pArg1, pArg2, pArg3);
    return pArg1;
}

}
namespace dbg_1416F28F0 {
static __forceinline long long sub_00000001416F28F0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1406003A0 {
static __forceinline void* sub_00000001406003A0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140601080 {
static __forceinline bool sub_0000000140601080(char** pArg1)
{
    return **pArg1 != 0;
}

}
namespace dbg_1406010C0 {
static __forceinline long long sub_00000001406010C0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1406010E0 {
struct Object_140505670;
struct Object_140505670
{
    char _unk0x00[0x1];
};

static __forceinline void* sub_00000001406010E0(Object_140505670** pArg1)
{
    ++*pArg1;
    return pArg1;
}

}
namespace dbg_1404E2500 {
class sub_00000001404E2500
{
public:
    sub_00000001404E2500(void* pFirst, void* pSecond);

    void* m_pFirst;                 // +0x00
    void* m_pSecond;                // +0x08
};

__forceinline sub_00000001404E2500::sub_00000001404E2500(void* pFirst, void* pSecond)
    : m_pFirst(pFirst), m_pSecond(pSecond)
{
}

}
namespace dbg_1404DCE80 {
static __forceinline void* sub_00000001404E2500(void* a0, void* a1, void* a2) { return (void*)new (Rel_Place(), (void*)a0) dbg_1404E2500::sub_00000001404E2500((void*)a1, (void*)a2); }

static __forceinline void* sub_00000001404DCE80(void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001404E2500(pArg1, pArg2, pArg3);
    return pArg1;
}

}
namespace dbg_1404E0CA0 {
static __forceinline void* sub_00000001404E0CA0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1404E2F30 {
struct Object_1404E2F30;
struct Object_1404E2F30
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

static __forceinline bool sub_00000001404E2F30(Object_1404E2F30* pArg1)
{
    return pArg1->p00 != pArg1->p08;
}

}
namespace dbg_1404E30C0 {
static __forceinline long long sub_00000001404E30C0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1404E3180 {
struct Object_140388BE0;
struct Object_140388BE0
{
    char _unk0x00[0x4];
};

static __forceinline void* sub_00000001404E3180(Object_140388BE0** pArg1)
{
    ++*pArg1;
    return pArg1;
}

}
namespace dbg_1436EACA0 {
struct Object_1404DF300;
struct Object_1404DF300_1;
struct Object_1404DF300_2;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1404DF300
{
    int n00;                            // 0x00
};
struct Object_1404DF300_1
{
    unsigned int n00;                   // 0x00
};
struct Object_1404DF300_2
{
    void* _unk0x00[3];
};

static __forceinline void* sub_00000001404DCE80(void* a0, void* a1, void* a2) { return (void*)dbg_1404DCE80::sub_00000001404DCE80((void*)a0, (void*)a1, (void*)a2); }
int sub_00000001436EA170(void*, void*, void*, int);
void* sub_00000001436EB000(void*);
static __forceinline void sub_00000001404E3180(void* a0) { dbg_1404E3180::sub_00000001404E3180((dbg_1404E3180::Object_140388BE0**)a0); }

static __forceinline int sub_00000001436EACA0(void* pArg1, void* pArg2, Object_1404DF300_1* pArg3, int nArg4)
{
    Object_1404DF300 tLocal1;
    tLocal1.n00 = 0xFFFD;
    bool nLocal2 = (pArg3->n00 >> 31 & 1) != 0;
    pArg3->n00 &= 0xBFFFFFFF;
    pArg3->n00 &= 0x7FFFFFFF;
    void* pLocal3 = sub_00000001436EB000(pArg2);
    Object_1404DF300_2 tLocal5;
    void* pLocal4 = sub_00000001404DCE80(&tLocal5, &tLocal1, (char*)(&tLocal1) + 4);
    int nLocal6 = sub_00000001436EA170(pLocal4, pLocal3, pArg3, nArg4);
    if (nLocal6)
    {
        if (nLocal6 != 3)
        {
            pArg3->n00 |= 0x40000000;
            ((Bits32_31_1*)&pArg3->n00)->b = nLocal2 != 0;
        }
        return nLocal6;
    }
    if (nLocal2)
    {
        sub_00000001404E3180(pArg1);
    }
    return 0;
}

}
namespace dbg_1436EB8E0 {
struct Object_1416F2050;
struct Object_1416F2050
{
    char _unk0x00[0x1];
};

static __forceinline bool sub_00000001436EB8E0(Object_1416F2050*** pArg1, short nArg2)
{
    ++**pArg1;
    return true;
}

}
namespace dbg_1437A40B0 {
struct Object_1437A40B0;
struct Object_1437A40B0_1;
struct Bits32_0_24 { unsigned int b : 24; };
struct Object_1437A40B0
{
    unsigned int n00;                   // 0x00
};
struct Object_1437A40B0_1
{
    unsigned short n00;                 // 0x00
};

bool sub_00000001437A4D20(unsigned short);
bool sub_00000001437A4DA0(unsigned int);

static __forceinline int sub_00000001437A40B0(unsigned int in, Object_1437A40B0_1* out, Object_1437A40B0* state)
{
    if (!(state->n00 >> 24 & 3))
    {
        if (!sub_00000001437A4DA0(in))
        {
            return 3;
        }
        if (in < 0x10000)
        {
            if (sub_00000001437A4D20(*(unsigned short*)&in))
            {
                return 3;
            }
            out->n00 = *(unsigned short*)&in;
            return 0;
        }
        ((Bits32_0_24*)&state->n00)->b = in;
        state->n00 = state->n00 & 0xFCFFFFFF | 0x1000000;
        state->n00 = state->n00 & 0xCFFFFFFF | 0x10000000;
        out->n00 = (unsigned short)(((state->n00 & 0xFFFFFF) >> 16) - 1 << 6 | 0xD800 | (state->n00 & 0xFFFFFF & 0xFFFF) >> 10);
        return 2;
    }
    state->n00 &= 0xFCFFFFFF;
    state->n00 &= 0xCFFFFFFF;
    out->n00 = (unsigned short)(state->n00 & 0xFFFFFF & 1023 | 0xDC00);
    return 0;
}

}
namespace dbg_1436EA170 {
struct Object_1404E2F30;
struct Object_1437A40B0;
struct Object_1437A40B0_1;
struct Object_1436E9EB0;
struct Object_1436E9EB0_1;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436E9EB0
{
    unsigned int n00;                   // 0x00
};
struct Object_1436E9EB0_1
{
    unsigned int n00;                   // 0x00
};

static __forceinline void* sub_00000001404E0CA0(void* a0) { return (void*)dbg_1404E0CA0::sub_00000001404E0CA0((void*)a0); }
static __forceinline bool sub_00000001404E2F30(Object_1404E2F30* a0) { return dbg_1404E2F30::sub_00000001404E2F30((dbg_1404E2F30::Object_1404E2F30*)a0); }
static __forceinline void* sub_00000001404E30C0(void* a0) { return (void*)(unsigned long long)dbg_1404E30C0::sub_00000001404E30C0((char*)a0); }
static __forceinline void sub_00000001404E3180(void* a0) { dbg_1404E3180::sub_00000001404E3180((dbg_1404E3180::Object_140388BE0**)a0); }
static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline int sub_00000001436EACA0(void* a0, void* a1, void* a2, int a3) { return dbg_1436EACA0::sub_00000001436EACA0((void*)a0, (void*)a1, (dbg_1436EACA0::Object_1404DF300_1*)a2, a3); }
void* sub_00000001436EB000(void*);
static __forceinline bool sub_00000001436EB8E0(void* a0, unsigned short a1) { return dbg_1436EB8E0::sub_00000001436EB8E0((dbg_1436EB8E0::Object_1416F2050***)a0, (short)a1); }
static __forceinline int sub_00000001437A40B0(unsigned int a0, Object_1437A40B0_1* a1, Object_1437A40B0* a2) { return dbg_1437A40B0::sub_00000001437A40B0((unsigned int)a0, (dbg_1437A40B0::Object_1437A40B0_1*)a1, (dbg_1437A40B0::Object_1437A40B0*)a2); }

static __forceinline int sub_00000001436EA170(void* in, void* out, Object_1436E9EB0* state, int options)
{
    int result = state->n00 >> 26 & 3 ? 1 : (state->n00 >> 24 & 3 ? 2 : 0);
    if (state->n00 >> 30 & 1)
    {
        void* pLocal2 = sub_00000001436EB000(out);
        void* pLocal3 = sub_00000001404E0CA0(in);
        result = sub_00000001436EACA0(pLocal3, pLocal2, state, options);
        if (result)
        {
            return result;
        }
    }
    while (sub_00000001404E2F30((Object_1404E2F30*)in))
    {
        ((Bits32_31_1*)&state->n00)->b = !(state->n00 >> 26 & 3);
        unsigned int savedState = state->n00;
        unsigned short ch;
        result = sub_00000001437A40B0(((Object_1436E9EB0_1*)sub_00000001404E30C0(in))->n00, (Object_1437A40B0_1*)(&ch), (Object_1437A40B0*)state);
        if (result == 3)
        {
            if (sub_00000001404E3220(options, 1) != 1)
            {
                return 3;
            }
            void* pLocal6 = sub_00000001436EB000(out);
            void* pLocal7 = sub_00000001404E0CA0(in);
            result = sub_00000001436EACA0(pLocal7, pLocal6, state, options);
            if (result)
            {
                return result;
            }
        }
        else
        {
            if (result != 1 && !sub_00000001436EB8E0(out, ch))
            {
                state->n00 = savedState;
                return 2;
            }
            if (result != 2)
            {
                sub_00000001404E3180(in);
            }
        }
    }
    return result;
}

}
namespace dbg_1436EA430 {
struct Object_1404DF300;
struct Object_1404DF300_1;
struct Object_1404DF300_2;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1404DF300
{
    int n00;                            // 0x00
};
struct Object_1404DF300_1
{
    unsigned int n00;                   // 0x00
};
struct Object_1404DF300_2
{
    void* _unk0x00[3];
};

static __forceinline void* sub_00000001404DCE80(void* a0, void* a1, void* a2) { return (void*)dbg_1404DCE80::sub_00000001404DCE80((void*)a0, (void*)a1, (void*)a2); }
static __forceinline int sub_00000001436EA170(void* a0, void* a1, void* a2, int a3) { return dbg_1436EA170::sub_00000001436EA170((void*)a0, (void*)a1, (dbg_1436EA170::Object_1436E9EB0*)a2, a3); }
void* sub_00000001436EB000(void*);
static __forceinline void sub_00000001406010E0(void* a0) { dbg_1406010E0::sub_00000001406010E0((dbg_1406010E0::Object_140505670**)a0); }

static __forceinline int sub_00000001436EA430(void* pArg1, void* pArg2, Object_1404DF300_1* pArg3, int nArg4)
{
    Object_1404DF300 tLocal1;
    tLocal1.n00 = 0xFFFD;
    bool nLocal2 = (pArg3->n00 >> 31 & 1) != 0;
    pArg3->n00 &= 0xBFFFFFFF;
    pArg3->n00 &= 0x7FFFFFFF;
    void* pLocal3 = sub_00000001436EB000(pArg2);
    Object_1404DF300_2 tLocal5;
    void* pLocal4 = sub_00000001404DCE80(&tLocal5, &tLocal1, (char*)(&tLocal1) + 4);
    int nLocal6 = sub_00000001436EA170(pLocal4, pLocal3, pArg3, nArg4);
    if (nLocal6)
    {
        if (nLocal6 != 3)
        {
            pArg3->n00 |= 0x40000000;
            ((Bits32_31_1*)&pArg3->n00)->b = nLocal2 != 0;
        }
        return nLocal6;
    }
    if (nLocal2)
    {
        sub_00000001406010E0(pArg1);
    }
    return 0;
}

}
namespace dbg_1437A4610 {
struct Object_143748B50;
struct Bits32_0_24 { unsigned int b : 24; };
struct Object_143748B50
{
    int n00;                            // 0x00
};

static __forceinline bool sub_00000001437A4610(unsigned char nArg1, Object_143748B50* state)
{
    if (!(nArg1 & 128))
    {
        ((Bits32_0_24*)&state->n00)->b = nArg1;
        state->n00 &= 0xCFFFFFFF;
    }
    else
    {
        if ((nArg1 & 224) == 192)
        {
            if (nArg1 < 194)
            {
                return false;
            }
            ((Bits32_0_24*)&state->n00)->b = nArg1 & 31;
            state->n00 = state->n00 & 0xCFFFFFFF | 0x10000000;
        }
        else
        {
            if ((nArg1 & 240) == 224)
            {
                ((Bits32_0_24*)&state->n00)->b = nArg1 & 15;
                state->n00 = state->n00 & 0xCFFFFFFF | 0x20000000;
            }
            else
            {
                if ((nArg1 & 248) == 240)
                {
                    if (nArg1 >= 245)
                    {
                        return false;
                    }
                    ((Bits32_0_24*)&state->n00)->b = nArg1 & 7;
                    state->n00 |= 0x30000000;
                }
                else
                {
                    return false;
                }
            }
        }
    }
    return true;
}

}
namespace dbg_1437A4780 {
static __forceinline bool sub_00000001437A4780(unsigned char code, unsigned int* state)
{
    switch ((int)(*state >> 28 & 3))
    {
    case 1:
        if ((*state & 0xFFFFFF) < 2)
        {
            *state &= 0xCFFFFFFF;
            return false;
        }
        break;
    case 2:
        if (!(*state & 0xFFFFFF) && code < 160 || (*state & 0xFFFFFF) == 13 && code >= 160)
        {
            *state &= 0xCFFFFFFF;
            return false;
        }
        break;
    case 3:
        if (!(*state & 0xFFFFFF) && code < 144 || (*state & 0xFFFFFF) == 4 && code >= 144)
        {
            *state &= 0xCFFFFFFF;
            return false;
        }
    }
    return true;
}

}
namespace dbg_1437A48A0 {
struct Object_1437A48A0;
struct Bits32_0_24 { unsigned int b : 24; };
struct Object_1437A48A0
{
    int n00;                            // 0x00
};

static __forceinline bool sub_00000001437A48A0(unsigned char nArg1, Object_1437A48A0* state)
{
    if ((nArg1 & 192) != 128)
    {
        state->n00 &= 0xCFFFFFFF;
        return false;
    }
    ((Bits32_0_24*)&state->n00)->b = (state->n00 & 0xFFFFFF) << 6;
    ((Bits32_0_24*)&state->n00)->b |= nArg1 & 63;
    return true;
}

}
namespace dbg_1437A4CB0 {
static __forceinline bool sub_00000001437A4CB0(unsigned int nArg1)
{
    return nArg1 < 0x110000 && ((nArg1 & 0xFFFE) == 0xFFFE || nArg1 >= 0xFDD0 && nArg1 < 0xFDF0);
}

}
namespace dbg_1437A4210 {
struct Object_1437A4210;
struct Object_1437A4210_1;
struct Bits32_26_2 { unsigned int : 26; unsigned int b : 2; };
struct Bits32_28_2 { unsigned int : 28; unsigned int b : 2; };
struct Object_1437A4210
{
    unsigned int n00;                   // 0x00
};
struct Object_1437A4210_1
{
    int n00;                            // 0x00
};

static __forceinline bool sub_00000001437A4610(unsigned char a0, void* a1) { return dbg_1437A4610::sub_00000001437A4610((unsigned char)a0, (dbg_1437A4610::Object_143748B50*)a1); }
static __forceinline bool sub_00000001437A4780(unsigned char a0, void* a1) { return dbg_1437A4780::sub_00000001437A4780((unsigned char)a0, (unsigned int*)a1); }
static __forceinline bool sub_00000001437A48A0(unsigned char a0, void* a1) { return dbg_1437A48A0::sub_00000001437A48A0((unsigned char)a0, (dbg_1437A48A0::Object_1437A48A0*)a1); }
static __forceinline bool sub_00000001437A4CB0(int a0) { return dbg_1437A4CB0::sub_00000001437A4CB0((unsigned int)a0); }

static __forceinline int sub_00000001437A4210(unsigned char in, Object_1437A4210_1* out, Object_1437A4210* state)
{
    switch (state->n00 >> 26 & 3)
    {
    case 0:
        if (!sub_00000001437A4610(in, state))
        {
            return 3;
        }
        if (!(state->n00 >> 28 & 3))
        {
            out->n00 = state->n00 & 0xFFFFFF;
            return 0;
        }
        state->n00 = state->n00 & 0xF3FFFFFF | 0x4000000;
        return 1;
    case 1:
        if (!sub_00000001437A4780(in, state))
        {
            state->n00 &= 0xF3FFFFFF;
            return 3;
        }
    default:
        if (state->n00 >> 28 & 3)
        {
            if (!sub_00000001437A48A0(in, state))
            {
                state->n00 &= 0xF3FFFFFF;
                return 3;
            }
            ((Bits32_26_2*)&state->n00)->b = (state->n00 >> 26 & 3) + 1;
            if ((((Bits32_28_2*)&state->n00)->b = (state->n00 >> 28 & 3) - 1))
            {
                return 1;
            }
        }
        state->n00 &= 0xF3FFFFFF;
        if (sub_00000001437A4CB0(state->n00 & 0xFFFFFF))
        {
            return 3;
        }
        out->n00 = state->n00 & 0xFFFFFF;
        return 0;
    }
}

}
namespace dbg_1437A3F70 {
struct Object_1437A3BC0;
struct Bits32_0_24 { unsigned int b : 24; };
struct Object_1437A3BC0
{
    unsigned int n00;                   // 0x00
};

static __forceinline int sub_00000001437A40B0(int a0, void* a1, void* a2) { return dbg_1437A40B0::sub_00000001437A40B0((unsigned int)a0, (dbg_1437A40B0::Object_1437A40B0_1*)a1, (dbg_1437A40B0::Object_1437A40B0*)a2); }
static __forceinline int sub_00000001437A4210(unsigned char a0, void* a1, void* a2) { return dbg_1437A4210::sub_00000001437A4210((unsigned char)a0, (dbg_1437A4210::Object_1437A4210_1*)a1, (dbg_1437A4210::Object_1437A4210*)a2); }

static __forceinline int sub_00000001437A3F70(unsigned char in, void* out, Object_1437A3BC0* state)
{
    if (!(state->n00 >> 24 & 3))
    {
        int nLocal2;
        int result = sub_00000001437A4210(in, &nLocal2, state);
        if (result)
        {
            return result;
        }
        ((Bits32_0_24*)&state->n00)->b = nLocal2;
    }
    return sub_00000001437A40B0(state->n00 & 0xFFFFFF, out, state);
}

}
namespace dbg_1436E93B0 {
struct Object_1436E93B0;
struct Object_1436E93B0_1;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436E93B0
{
    unsigned int n00;                   // 0x00
};
struct Object_1436E93B0_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline void* sub_00000001406003A0(void* a0) { return (void*)dbg_1406003A0::sub_00000001406003A0((void*)a0); }
static __forceinline bool sub_0000000140601080(char** a0) { return dbg_140601080::sub_0000000140601080((char**)a0); }
static __forceinline void* sub_00000001406010C0(void* a0) { return (void*)(unsigned long long)dbg_1406010C0::sub_00000001406010C0((char*)a0); }
static __forceinline void sub_00000001406010E0(void* a0) { dbg_1406010E0::sub_00000001406010E0((dbg_1406010E0::Object_140505670**)a0); }
static __forceinline int sub_00000001436EA430(void* a0, void* a1, void* a2, int a3) { return dbg_1436EA430::sub_00000001436EA430((void*)a0, (void*)a1, (dbg_1436EA430::Object_1404DF300_1*)a2, a3); }
void* sub_00000001436EB000(void*);
static __forceinline bool sub_00000001436EB8E0(void* a0, unsigned short a1) { return dbg_1436EB8E0::sub_00000001436EB8E0((dbg_1436EB8E0::Object_1416F2050***)a0, (short)a1); }
static __forceinline int sub_00000001437A3F70(unsigned char a0, void* a1, void* a2) { return dbg_1437A3F70::sub_00000001437A3F70((unsigned char)a0, (void*)a1, (dbg_1437A3F70::Object_1437A3BC0*)a2); }

static __forceinline int sub_00000001436E93B0(void* in, void* out, Object_1436E93B0* state, int options)
{
    int result = state->n00 >> 26 & 3 ? 1 : (state->n00 >> 24 & 3 ? 2 : 0);
    if (state->n00 >> 30 & 1)
    {
        void* pLocal2 = sub_00000001436EB000(out);
        void* pLocal3 = sub_00000001406003A0(in);
        result = sub_00000001436EA430(pLocal3, pLocal2, state, options);
        if (result)
        {
            return result;
        }
    }
    while (sub_0000000140601080((char**)in))
    {
        ((Bits32_31_1*)&state->n00)->b = !(state->n00 >> 26 & 3);
        unsigned int savedState = state->n00;
        unsigned short ch;
        result = sub_00000001437A3F70(((Object_1436E93B0_1*)sub_00000001406010C0(in))->n00, &ch, state);
        if (result == 3)
        {
            if (sub_00000001404E3220(options, 1) != 1)
            {
                return 3;
            }
            void* pLocal6 = sub_00000001436EB000(out);
            void* pLocal7 = sub_00000001406003A0(in);
            result = sub_00000001436EA430(pLocal7, pLocal6, state, options);
            if (result)
            {
                return result;
            }
        }
        else
        {
            if (result != 1 && !sub_00000001436EB8E0(out, ch))
            {
                state->n00 = savedState;
                return 2;
            }
            if (result != 2)
            {
                sub_00000001406010E0(in);
            }
        }
    }
    return result;
}

}
namespace dbg_1416F0550 {
struct Object_1404DF300;
struct Object_1404DF300_1;
struct Object_1404DF300_2;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1404DF300
{
    int n00;                            // 0x00
};
struct Object_1404DF300_1
{
    unsigned int n00;                   // 0x00
};
struct Object_1404DF300_2
{
    void* _unk0x00[3];
};

static __forceinline void* sub_00000001404DCE80(void* a0, void* a1, void* a2) { return (void*)dbg_1404DCE80::sub_00000001404DCE80((void*)a0, (void*)a1, (void*)a2); }
int sub_00000001416EF870(void*, void*, void*, int);
void* sub_00000001416F0860(void*);
static __forceinline void sub_00000001404E3180(void* a0) { dbg_1404E3180::sub_00000001404E3180((dbg_1404E3180::Object_140388BE0**)a0); }

static __forceinline int sub_00000001416F0550(void* pArg1, void* pArg2, Object_1404DF300_1* pArg3, int nArg4)
{
    Object_1404DF300 tLocal1;
    tLocal1.n00 = 0xFFFD;
    bool nLocal2 = (pArg3->n00 >> 31 & 1) != 0;
    pArg3->n00 &= 0xBFFFFFFF;
    pArg3->n00 &= 0x7FFFFFFF;
    void* pLocal3 = sub_00000001416F0860(pArg2);
    Object_1404DF300_2 tLocal5;
    void* pLocal4 = sub_00000001404DCE80(&tLocal5, &tLocal1, (char*)(&tLocal1) + 4);
    int nLocal6 = sub_00000001416EF870(pLocal4, pLocal3, pArg3, nArg4);
    if (nLocal6)
    {
        if (nLocal6 != 3)
        {
            pArg3->n00 |= 0x40000000;
            ((Bits32_31_1*)&pArg3->n00)->b = nLocal2 != 0;
        }
        return nLocal6;
    }
    if (nLocal2)
    {
        sub_00000001404E3180(pArg1);
    }
    return 0;
}

}
namespace dbg_1416F20F0 {
struct Object_1416F20F0;
struct Object_1416F20F0
{
    unsigned short* p00;                    // 0x00
    unsigned short* p08;                    // 0x08
};

static __forceinline unsigned char sub_00000001416F20F0(Object_1416F20F0* pArg1, unsigned short nArg2)
{
    if (pArg1->p00 == pArg1->p08)
        return 0;
    *pArg1->p00 = nArg2;
    ++pArg1->p00;
    return 1;
}

}
namespace dbg_1416EF870 {
struct Object_1404E2F30;
struct Object_1437A40B0;
struct Object_1437A40B0_1;
struct Object_1436E9EB0;
struct Object_1436E9EB0_1;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436E9EB0
{
    unsigned int n00;                   // 0x00
};
struct Object_1436E9EB0_1
{
    unsigned int n00;                   // 0x00
};

static __forceinline void* sub_00000001404E0CA0(void* a0) { return (void*)dbg_1404E0CA0::sub_00000001404E0CA0((void*)a0); }
static __forceinline bool sub_00000001404E2F30(Object_1404E2F30* a0) { return dbg_1404E2F30::sub_00000001404E2F30((dbg_1404E2F30::Object_1404E2F30*)a0); }
static __forceinline void* sub_00000001404E30C0(void* a0) { return (void*)(unsigned long long)dbg_1404E30C0::sub_00000001404E30C0((char*)a0); }
static __forceinline void sub_00000001404E3180(void* a0) { dbg_1404E3180::sub_00000001404E3180((dbg_1404E3180::Object_140388BE0**)a0); }
static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline int sub_00000001416F0550(void* a0, void* a1, void* a2, int a3) { return dbg_1416F0550::sub_00000001416F0550((void*)a0, (void*)a1, (dbg_1416F0550::Object_1404DF300_1*)a2, a3); }
void* sub_00000001416F0860(void*);
static __forceinline unsigned char sub_00000001416F20F0(void* a0, unsigned short a1) { return (unsigned char)dbg_1416F20F0::sub_00000001416F20F0((dbg_1416F20F0::Object_1416F20F0*)a0, (unsigned short)a1); }
static __forceinline int sub_00000001437A40B0(unsigned int a0, Object_1437A40B0_1* a1, Object_1437A40B0* a2) { return dbg_1437A40B0::sub_00000001437A40B0((unsigned int)a0, (dbg_1437A40B0::Object_1437A40B0_1*)a1, (dbg_1437A40B0::Object_1437A40B0*)a2); }

static __forceinline int sub_00000001416EF870(void* in, void* out, Object_1436E9EB0* state, int options)
{
    int result = state->n00 >> 26 & 3 ? 1 : (state->n00 >> 24 & 3 ? 2 : 0);
    if (state->n00 >> 30 & 1)
    {
        void* pLocal2 = sub_00000001416F0860(out);
        void* pLocal3 = sub_00000001404E0CA0(in);
        result = sub_00000001416F0550(pLocal3, pLocal2, state, options);
        if (result)
        {
            return result;
        }
    }
    while (sub_00000001404E2F30((Object_1404E2F30*)in))
    {
        ((Bits32_31_1*)&state->n00)->b = !(state->n00 >> 26 & 3);
        unsigned int savedState = state->n00;
        unsigned short ch;
        result = sub_00000001437A40B0(((Object_1436E9EB0_1*)sub_00000001404E30C0(in))->n00, (Object_1437A40B0_1*)(&ch), (Object_1437A40B0*)state);
        if (result == 3)
        {
            if (sub_00000001404E3220(options, 1) != 1)
            {
                return 3;
            }
            void* pLocal6 = sub_00000001416F0860(out);
            void* pLocal7 = sub_00000001404E0CA0(in);
            result = sub_00000001416F0550(pLocal7, pLocal6, state, options);
            if (result)
            {
                return result;
            }
        }
        else
        {
            if (result != 1 && !sub_00000001416F20F0(out, ch))
            {
                state->n00 = savedState;
                return 2;
            }
            if (result != 2)
            {
                sub_00000001404E3180(in);
            }
        }
    }
    return result;
}

}
namespace dbg_1436EA5E0 {
struct Object_1404DF300;
struct Object_1404DF300_1;
struct Object_1404DF300_2;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1404DF300
{
    int n00;                            // 0x00
};
struct Object_1404DF300_1
{
    unsigned int n00;                   // 0x00
};
struct Object_1404DF300_2
{
    void* _unk0x00[3];
};

static __forceinline void* sub_00000001404DCE80(void* a0, void* a1, void* a2) { return (void*)dbg_1404DCE80::sub_00000001404DCE80((void*)a0, (void*)a1, (void*)a2); }
static __forceinline int sub_00000001416EF870(void* a0, void* a1, void* a2, int a3) { return dbg_1416EF870::sub_00000001416EF870((void*)a0, (void*)a1, (dbg_1416EF870::Object_1436E9EB0*)a2, a3); }
void* sub_00000001416F0860(void*);
static __forceinline void sub_00000001406010E0(void* a0) { dbg_1406010E0::sub_00000001406010E0((dbg_1406010E0::Object_140505670**)a0); }

static __forceinline int sub_00000001436EA5E0(void* pArg1, void* pArg2, Object_1404DF300_1* pArg3, int nArg4)
{
    Object_1404DF300 tLocal1;
    tLocal1.n00 = 0xFFFD;
    bool nLocal2 = (pArg3->n00 >> 31 & 1) != 0;
    pArg3->n00 &= 0xBFFFFFFF;
    pArg3->n00 &= 0x7FFFFFFF;
    void* pLocal3 = sub_00000001416F0860(pArg2);
    Object_1404DF300_2 tLocal5;
    void* pLocal4 = sub_00000001404DCE80(&tLocal5, &tLocal1, (char*)(&tLocal1) + 4);
    int nLocal6 = sub_00000001416EF870(pLocal4, pLocal3, pArg3, nArg4);
    if (nLocal6)
    {
        if (nLocal6 != 3)
        {
            pArg3->n00 |= 0x40000000;
            ((Bits32_31_1*)&pArg3->n00)->b = nLocal2 != 0;
        }
        return nLocal6;
    }
    if (nLocal2)
    {
        sub_00000001406010E0(pArg1);
    }
    return 0;
}

}
namespace dbg_1436E9670 {
struct Object_1436E93B0;
struct Object_1436E93B0_1;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436E93B0
{
    unsigned int n00;                   // 0x00
};
struct Object_1436E93B0_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline void* sub_00000001406003A0(void* a0) { return (void*)dbg_1406003A0::sub_00000001406003A0((void*)a0); }
static __forceinline bool sub_0000000140601080(char** a0) { return dbg_140601080::sub_0000000140601080((char**)a0); }
static __forceinline void* sub_00000001406010C0(void* a0) { return (void*)(unsigned long long)dbg_1406010C0::sub_00000001406010C0((char*)a0); }
static __forceinline void sub_00000001406010E0(void* a0) { dbg_1406010E0::sub_00000001406010E0((dbg_1406010E0::Object_140505670**)a0); }
static __forceinline int sub_00000001436EA5E0(void* a0, void* a1, void* a2, int a3) { return dbg_1436EA5E0::sub_00000001436EA5E0((void*)a0, (void*)a1, (dbg_1436EA5E0::Object_1404DF300_1*)a2, a3); }
void* sub_00000001416F0860(void*);
static __forceinline unsigned char sub_00000001416F20F0(void* a0, unsigned short a1) { return (unsigned char)dbg_1416F20F0::sub_00000001416F20F0((dbg_1416F20F0::Object_1416F20F0*)a0, (unsigned short)a1); }
static __forceinline int sub_00000001437A3F70(unsigned char a0, void* a1, void* a2) { return dbg_1437A3F70::sub_00000001437A3F70((unsigned char)a0, (void*)a1, (dbg_1437A3F70::Object_1437A3BC0*)a2); }

static __forceinline int sub_00000001436E9670(void* in, void* out, Object_1436E93B0* state, int options)
{
    int result = state->n00 >> 26 & 3 ? 1 : (state->n00 >> 24 & 3 ? 2 : 0);
    if (state->n00 >> 30 & 1)
    {
        void* pLocal2 = sub_00000001416F0860(out);
        void* pLocal3 = sub_00000001406003A0(in);
        result = sub_00000001436EA5E0(pLocal3, pLocal2, state, options);
        if (result)
        {
            return result;
        }
    }
    while (sub_0000000140601080((char**)in))
    {
        ((Bits32_31_1*)&state->n00)->b = !(state->n00 >> 26 & 3);
        unsigned int savedState = state->n00;
        unsigned short ch;
        result = sub_00000001437A3F70(((Object_1436E93B0_1*)sub_00000001406010C0(in))->n00, &ch, state);
        if (result == 3)
        {
            if (sub_00000001404E3220(options, 1) != 1)
            {
                return 3;
            }
            void* pLocal6 = sub_00000001416F0860(out);
            void* pLocal7 = sub_00000001406003A0(in);
            result = sub_00000001436EA5E0(pLocal7, pLocal6, state, options);
            if (result)
            {
                return result;
            }
        }
        else
        {
            if (result != 1 && !sub_00000001416F20F0(out, ch))
            {
                state->n00 = savedState;
                return 2;
            }
            if (result != 2)
            {
                sub_00000001406010E0(in);
            }
        }
    }
    return result;
}

}
namespace dbg_1406003B0 {
static __forceinline void* sub_00000001406003B0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1405E45A0 {
struct Object_1404E2F30;
struct Object_1404E2F30
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

static __forceinline bool sub_00000001405E45A0(Object_1404E2F30* pArg1)
{
    return pArg1->p00 != pArg1->p08;
}

}
namespace dbg_1405E45F0 {
static __forceinline long long sub_00000001405E45F0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1405E4610 {
struct Object_140505670;
struct Object_140505670
{
    char _unk0x00[0x1];
};

static __forceinline void* sub_00000001405E4610(Object_140505670** pArg1)
{
    ++*pArg1;
    return pArg1;
}

}
namespace dbg_1436EAAF0 {
struct Object_1404DF300;
struct Object_1404DF300_1;
struct Object_1404DF300_2;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1404DF300
{
    int n00;                            // 0x00
};
struct Object_1404DF300_1
{
    unsigned int n00;                   // 0x00
};
struct Object_1404DF300_2
{
    void* _unk0x00[3];
};

static __forceinline void* sub_00000001404DCE80(void* a0, void* a1, void* a2) { return (void*)dbg_1404DCE80::sub_00000001404DCE80((void*)a0, (void*)a1, (void*)a2); }
int sub_00000001436E9EB0(void*, void*, void*, int);
void* sub_00000001436EAFF0(void*);
static __forceinline void sub_00000001404E3180(void* a0) { dbg_1404E3180::sub_00000001404E3180((dbg_1404E3180::Object_140388BE0**)a0); }

static __forceinline int sub_00000001436EAAF0(void* pArg1, void* pArg2, Object_1404DF300_1* pArg3, int nArg4)
{
    Object_1404DF300 tLocal1;
    tLocal1.n00 = 0xFFFD;
    bool nLocal2 = (pArg3->n00 >> 31 & 1) != 0;
    pArg3->n00 &= 0xBFFFFFFF;
    pArg3->n00 &= 0x7FFFFFFF;
    void* pLocal3 = sub_00000001436EAFF0(pArg2);
    Object_1404DF300_2 tLocal5;
    void* pLocal4 = sub_00000001404DCE80(&tLocal5, &tLocal1, (char*)(&tLocal1) + 4);
    int nLocal6 = sub_00000001436E9EB0(pLocal4, pLocal3, pArg3, nArg4);
    if (nLocal6)
    {
        if (nLocal6 != 3)
        {
            pArg3->n00 |= 0x40000000;
            ((Bits32_31_1*)&pArg3->n00)->b = nLocal2 != 0;
        }
        return nLocal6;
    }
    if (nLocal2)
    {
        sub_00000001404E3180(pArg1);
    }
    return 0;
}

}
namespace dbg_1436EB870 {
struct Object_1416F2050;
struct Object_1416F2050
{
    char _unk0x00[0x1];
};

static __forceinline bool sub_00000001436EB870(Object_1416F2050*** pArg1, short nArg2)
{
    ++**pArg1;
    return true;
}

}
namespace dbg_1436E9EB0 {
struct Object_1404E2F30;
struct Object_1437A40B0;
struct Object_1437A40B0_1;
struct Object_1436E9EB0;
struct Object_1436E9EB0_1;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436E9EB0
{
    unsigned int n00;                   // 0x00
};
struct Object_1436E9EB0_1
{
    unsigned int n00;                   // 0x00
};

static __forceinline void* sub_00000001404E0CA0(void* a0) { return (void*)dbg_1404E0CA0::sub_00000001404E0CA0((void*)a0); }
static __forceinline bool sub_00000001404E2F30(Object_1404E2F30* a0) { return dbg_1404E2F30::sub_00000001404E2F30((dbg_1404E2F30::Object_1404E2F30*)a0); }
static __forceinline void* sub_00000001404E30C0(void* a0) { return (void*)(unsigned long long)dbg_1404E30C0::sub_00000001404E30C0((char*)a0); }
static __forceinline void sub_00000001404E3180(void* a0) { dbg_1404E3180::sub_00000001404E3180((dbg_1404E3180::Object_140388BE0**)a0); }
static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline int sub_00000001436EAAF0(void* a0, void* a1, void* a2, int a3) { return dbg_1436EAAF0::sub_00000001436EAAF0((void*)a0, (void*)a1, (dbg_1436EAAF0::Object_1404DF300_1*)a2, a3); }
void* sub_00000001436EAFF0(void*);
static __forceinline bool sub_00000001436EB870(void* a0, unsigned short a1) { return dbg_1436EB870::sub_00000001436EB870((dbg_1436EB870::Object_1416F2050***)a0, (short)a1); }
static __forceinline int sub_00000001437A40B0(unsigned int a0, Object_1437A40B0_1* a1, Object_1437A40B0* a2) { return dbg_1437A40B0::sub_00000001437A40B0((unsigned int)a0, (dbg_1437A40B0::Object_1437A40B0_1*)a1, (dbg_1437A40B0::Object_1437A40B0*)a2); }

static __forceinline int sub_00000001436E9EB0(void* in, void* out, Object_1436E9EB0* state, int options)
{
    int result = state->n00 >> 26 & 3 ? 1 : (state->n00 >> 24 & 3 ? 2 : 0);
    if (state->n00 >> 30 & 1)
    {
        void* pLocal2 = sub_00000001436EAFF0(out);
        void* pLocal3 = sub_00000001404E0CA0(in);
        result = sub_00000001436EAAF0(pLocal3, pLocal2, state, options);
        if (result)
        {
            return result;
        }
    }
    while (sub_00000001404E2F30((Object_1404E2F30*)in))
    {
        ((Bits32_31_1*)&state->n00)->b = !(state->n00 >> 26 & 3);
        unsigned int savedState = state->n00;
        unsigned short ch;
        result = sub_00000001437A40B0(((Object_1436E9EB0_1*)sub_00000001404E30C0(in))->n00, (Object_1437A40B0_1*)(&ch), (Object_1437A40B0*)state);
        if (result == 3)
        {
            if (sub_00000001404E3220(options, 1) != 1)
            {
                return 3;
            }
            void* pLocal6 = sub_00000001436EAFF0(out);
            void* pLocal7 = sub_00000001404E0CA0(in);
            result = sub_00000001436EAAF0(pLocal7, pLocal6, state, options);
            if (result)
            {
                return result;
            }
        }
        else
        {
            if (result != 1 && !sub_00000001436EB870(out, ch))
            {
                state->n00 = savedState;
                return 2;
            }
            if (result != 2)
            {
                sub_00000001404E3180(in);
            }
        }
    }
    return result;
}

}
namespace dbg_1436EA790 {
struct Object_1404DF300;
struct Object_1404DF300_1;
struct Object_1404DF300_2;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1404DF300
{
    int n00;                            // 0x00
};
struct Object_1404DF300_1
{
    unsigned int n00;                   // 0x00
};
struct Object_1404DF300_2
{
    void* _unk0x00[3];
};

static __forceinline void* sub_00000001404DCE80(void* a0, void* a1, void* a2) { return (void*)dbg_1404DCE80::sub_00000001404DCE80((void*)a0, (void*)a1, (void*)a2); }
static __forceinline int sub_00000001436E9EB0(void* a0, void* a1, void* a2, int a3) { return dbg_1436E9EB0::sub_00000001436E9EB0((void*)a0, (void*)a1, (dbg_1436E9EB0::Object_1436E9EB0*)a2, a3); }
void* sub_00000001436EAFF0(void*);
static __forceinline void sub_00000001405E4610(void* a0) { dbg_1405E4610::sub_00000001405E4610((dbg_1405E4610::Object_140505670**)a0); }

static __forceinline int sub_00000001436EA790(void* pArg1, void* pArg2, Object_1404DF300_1* pArg3, int nArg4)
{
    Object_1404DF300 tLocal1;
    tLocal1.n00 = 0xFFFD;
    bool nLocal2 = (pArg3->n00 >> 31 & 1) != 0;
    pArg3->n00 &= 0xBFFFFFFF;
    pArg3->n00 &= 0x7FFFFFFF;
    void* pLocal3 = sub_00000001436EAFF0(pArg2);
    Object_1404DF300_2 tLocal5;
    void* pLocal4 = sub_00000001404DCE80(&tLocal5, &tLocal1, (char*)(&tLocal1) + 4);
    int nLocal6 = sub_00000001436E9EB0(pLocal4, pLocal3, pArg3, nArg4);
    if (nLocal6)
    {
        if (nLocal6 != 3)
        {
            pArg3->n00 |= 0x40000000;
            ((Bits32_31_1*)&pArg3->n00)->b = nLocal2 != 0;
        }
        return nLocal6;
    }
    if (nLocal2)
    {
        sub_00000001405E4610(pArg1);
    }
    return 0;
}

}
namespace dbg_1436E9930 {
struct Object_1436E93B0;
struct Object_1436E93B0_1;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436E93B0
{
    unsigned int n00;                   // 0x00
};
struct Object_1436E93B0_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline void* sub_00000001406003B0(void* a0) { return (void*)dbg_1406003B0::sub_00000001406003B0((void*)a0); }
static __forceinline bool sub_00000001405E45A0(char** a0) { return dbg_1405E45A0::sub_00000001405E45A0((dbg_1405E45A0::Object_1404E2F30*)a0); }
static __forceinline void* sub_00000001405E45F0(void* a0) { return (void*)(unsigned long long)dbg_1405E45F0::sub_00000001405E45F0((char*)a0); }
static __forceinline void sub_00000001405E4610(void* a0) { dbg_1405E4610::sub_00000001405E4610((dbg_1405E4610::Object_140505670**)a0); }
static __forceinline int sub_00000001436EA790(void* a0, void* a1, void* a2, int a3) { return dbg_1436EA790::sub_00000001436EA790((void*)a0, (void*)a1, (dbg_1436EA790::Object_1404DF300_1*)a2, a3); }
void* sub_00000001436EAFF0(void*);
static __forceinline bool sub_00000001436EB870(void* a0, unsigned short a1) { return dbg_1436EB870::sub_00000001436EB870((dbg_1436EB870::Object_1416F2050***)a0, (short)a1); }
static __forceinline int sub_00000001437A3F70(unsigned char a0, void* a1, void* a2) { return dbg_1437A3F70::sub_00000001437A3F70((unsigned char)a0, (void*)a1, (dbg_1437A3F70::Object_1437A3BC0*)a2); }

static __forceinline int sub_00000001436E9930(void* in, void* out, Object_1436E93B0* state, int options)
{
    int result = state->n00 >> 26 & 3 ? 1 : (state->n00 >> 24 & 3 ? 2 : 0);
    if (state->n00 >> 30 & 1)
    {
        void* pLocal2 = sub_00000001436EAFF0(out);
        void* pLocal3 = sub_00000001406003B0(in);
        result = sub_00000001436EA790(pLocal3, pLocal2, state, options);
        if (result)
        {
            return result;
        }
    }
    while (sub_00000001405E45A0((char**)in))
    {
        ((Bits32_31_1*)&state->n00)->b = !(state->n00 >> 26 & 3);
        unsigned int savedState = state->n00;
        unsigned short ch;
        result = sub_00000001437A3F70(((Object_1436E93B0_1*)sub_00000001405E45F0(in))->n00, &ch, state);
        if (result == 3)
        {
            if (sub_00000001404E3220(options, 1) != 1)
            {
                return 3;
            }
            void* pLocal6 = sub_00000001436EAFF0(out);
            void* pLocal7 = sub_00000001406003B0(in);
            result = sub_00000001436EA790(pLocal7, pLocal6, state, options);
            if (result)
            {
                return result;
            }
        }
        else
        {
            if (result != 1 && !sub_00000001436EB870(out, ch))
            {
                state->n00 = savedState;
                return 2;
            }
            if (result != 2)
            {
                sub_00000001405E4610(in);
            }
        }
    }
    return result;
}

}
namespace dbg_1436EA940 {
struct Object_1404DF300;
struct Object_1404DF300_1;
struct Object_1404DF300_2;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1404DF300
{
    int n00;                            // 0x00
};
struct Object_1404DF300_1
{
    unsigned int n00;                   // 0x00
};
struct Object_1404DF300_2
{
    void* _unk0x00[3];
};

static __forceinline void* sub_00000001404DCE80(void* a0, void* a1, void* a2) { return (void*)dbg_1404DCE80::sub_00000001404DCE80((void*)a0, (void*)a1, (void*)a2); }
static __forceinline int sub_00000001416EF870(void* a0, void* a1, void* a2, int a3) { return dbg_1416EF870::sub_00000001416EF870((void*)a0, (void*)a1, (dbg_1416EF870::Object_1436E9EB0*)a2, a3); }
void* sub_00000001416F0860(void*);
static __forceinline void sub_00000001405E4610(void* a0) { dbg_1405E4610::sub_00000001405E4610((dbg_1405E4610::Object_140505670**)a0); }

static __forceinline int sub_00000001436EA940(void* pArg1, void* pArg2, Object_1404DF300_1* pArg3, int nArg4)
{
    Object_1404DF300 tLocal1;
    tLocal1.n00 = 0xFFFD;
    bool nLocal2 = (pArg3->n00 >> 31 & 1) != 0;
    pArg3->n00 &= 0xBFFFFFFF;
    pArg3->n00 &= 0x7FFFFFFF;
    void* pLocal3 = sub_00000001416F0860(pArg2);
    Object_1404DF300_2 tLocal5;
    void* pLocal4 = sub_00000001404DCE80(&tLocal5, &tLocal1, (char*)(&tLocal1) + 4);
    int nLocal6 = sub_00000001416EF870(pLocal4, pLocal3, pArg3, nArg4);
    if (nLocal6)
    {
        if (nLocal6 != 3)
        {
            pArg3->n00 |= 0x40000000;
            ((Bits32_31_1*)&pArg3->n00)->b = nLocal2 != 0;
        }
        return nLocal6;
    }
    if (nLocal2)
    {
        sub_00000001405E4610(pArg1);
    }
    return 0;
}

}
namespace dbg_1436E9BF0 {
struct Object_1436E93B0;
struct Object_1436E93B0_1;
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436E93B0
{
    unsigned int n00;                   // 0x00
};
struct Object_1436E93B0_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline void* sub_00000001406003B0(void* a0) { return (void*)dbg_1406003B0::sub_00000001406003B0((void*)a0); }
static __forceinline bool sub_00000001405E45A0(char** a0) { return dbg_1405E45A0::sub_00000001405E45A0((dbg_1405E45A0::Object_1404E2F30*)a0); }
static __forceinline void* sub_00000001405E45F0(void* a0) { return (void*)(unsigned long long)dbg_1405E45F0::sub_00000001405E45F0((char*)a0); }
static __forceinline void sub_00000001405E4610(void* a0) { dbg_1405E4610::sub_00000001405E4610((dbg_1405E4610::Object_140505670**)a0); }
static __forceinline int sub_00000001436EA940(void* a0, void* a1, void* a2, int a3) { return dbg_1436EA940::sub_00000001436EA940((void*)a0, (void*)a1, (dbg_1436EA940::Object_1404DF300_1*)a2, a3); }
void* sub_00000001416F0860(void*);
static __forceinline unsigned char sub_00000001416F20F0(void* a0, unsigned short a1) { return (unsigned char)dbg_1416F20F0::sub_00000001416F20F0((dbg_1416F20F0::Object_1416F20F0*)a0, (unsigned short)a1); }
static __forceinline int sub_00000001437A3F70(unsigned char a0, void* a1, void* a2) { return dbg_1437A3F70::sub_00000001437A3F70((unsigned char)a0, (void*)a1, (dbg_1437A3F70::Object_1437A3BC0*)a2); }

static __forceinline int sub_00000001436E9BF0(void* in, void* out, Object_1436E93B0* state, int options)
{
    int result = state->n00 >> 26 & 3 ? 1 : (state->n00 >> 24 & 3 ? 2 : 0);
    if (state->n00 >> 30 & 1)
    {
        void* pLocal2 = sub_00000001416F0860(out);
        void* pLocal3 = sub_00000001406003B0(in);
        result = sub_00000001436EA940(pLocal3, pLocal2, state, options);
        if (result)
        {
            return result;
        }
    }
    while (sub_00000001405E45A0((char**)in))
    {
        ((Bits32_31_1*)&state->n00)->b = !(state->n00 >> 26 & 3);
        unsigned int savedState = state->n00;
        unsigned short ch;
        result = sub_00000001437A3F70(((Object_1436E93B0_1*)sub_00000001405E45F0(in))->n00, &ch, state);
        if (result == 3)
        {
            if (sub_00000001404E3220(options, 1) != 1)
            {
                return 3;
            }
            void* pLocal6 = sub_00000001416F0860(out);
            void* pLocal7 = sub_00000001406003B0(in);
            result = sub_00000001436EA940(pLocal7, pLocal6, state, options);
            if (result)
            {
                return result;
            }
        }
        else
        {
            if (result != 1 && !sub_00000001416F20F0(out, ch))
            {
                state->n00 = savedState;
                return 2;
            }
            if (result != 2)
            {
                sub_00000001405E4610(in);
            }
        }
    }
    return result;
}

}
namespace dbg_1436EB610 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_00000001436EB610(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_1436EB640 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_00000001436EB640(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_1436EB090 {
struct Object_1436EB090;
struct Object_1436EB090_1;
struct Object_1436EB090_2;
struct Object_1436EB090_3;
struct Object_1436EB090_3
{
    void* _unk0x00[2];
};
struct Object_1436EB090_2
{
    void* _unk0x00[2];
};
struct Object_1436EB090_1
{
    void* _unk0x00[2];
};
struct Object_1436EB090
{
    void* _unk0x00[2];
};

static __forceinline int sub_00000001404E3210(int a0) { return dbg_1404E3210::sub_00000001404E3210(a0); }
static __forceinline int sub_00000001404E3220(int a0, int a1) { return dbg_1404E3220::sub_00000001404E3220(a0, a1); }
static __forceinline int sub_00000001404E41B0(int a0, int a1) { return dbg_1404E41B0::sub_00000001404E41B0(a0, a1); }
static __forceinline void* sub_00000001405E4320(void* a0, void* a1, void* a2) { return (void*)dbg_1405E4320::sub_00000001405E4320((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void* sub_00000001405E48A0(void* a0) { return (void*)(unsigned long long)dbg_1405E48A0::sub_00000001405E48A0((char*)a0); }
static __forceinline void* sub_00000001405FE8A0(void* a0, void* a1) { return (void*)dbg_1405FE8A0::sub_00000001405FE8A0((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001406011B0(void* a0) { return (void*)(unsigned long long)dbg_1406011B0::sub_00000001406011B0((char*)a0); }
static __forceinline void* sub_00000001416EE7B0(void* a0, void* a1, void* a2) { return (void*)dbg_1416EE7B0::sub_00000001416EE7B0((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void* sub_00000001416F28F0(void* a0) { return (void*)(unsigned long long)dbg_1416F28F0::sub_00000001416F28F0((char*)a0); }
static __forceinline int sub_00000001436E93B0(void* a0, void* a1, void* a2, int a3) { return dbg_1436E93B0::sub_00000001436E93B0((void*)a0, (void*)a1, (dbg_1436E93B0::Object_1436E93B0*)a2, a3); }
static __forceinline int sub_00000001436E9670(void* a0, void* a1, void* a2, int a3) { return dbg_1436E9670::sub_00000001436E9670((void*)a0, (void*)a1, (dbg_1436E9670::Object_1436E93B0*)a2, a3); }
static __forceinline int sub_00000001436E9930(void* a0, void* a1, void* a2, int a3) { return dbg_1436E9930::sub_00000001436E9930((void*)a0, (void*)a1, (dbg_1436E9930::Object_1436E93B0*)a2, a3); }
static __forceinline int sub_00000001436E9BF0(void* a0, void* a1, void* a2, int a3) { return dbg_1436E9BF0::sub_00000001436E9BF0((void*)a0, (void*)a1, (dbg_1436E9BF0::Object_1436E93B0*)a2, a3); }
static __forceinline void* sub_00000001436EB610(void* a0, void* a1) { return (void*)dbg_1436EB610::sub_00000001436EB610((dbg_1436EB610::D2Record140B65730Strc*)a0, (void*)a1); }
static __forceinline void* sub_00000001436EB640(void* a0, void* a1) { return (void*)dbg_1436EB640::sub_00000001436EB640((dbg_1436EB640::D2Record140B65730Strc*)a0, (void*)a1); }

static __forceinline int sub_00000001436EB090(long long in, long long n, short* out, long long size, long long* produced, long long* consumed, unsigned int* state, int options)
{
    if (sub_00000001404E3220(options, sub_00000001404E41B0(2, 8)) == 8)
    {
        if (size == 0)
        {
            if (produced)
                *produced = 0;
            if (consumed)
                *consumed = 0;
            return *state >> 26 & 3 ? 1 : 2;
        }
        --size;
    }
    long long lengthIn = 0;
    long long lengthOut = 0;
    Object_1436EB090 tLocal3;
    Object_1436EB090_1 tLocal4;
    Object_1436EB090_2 tLocal5;
    Object_1436EB090_3 tLocal6;
    void* pLocal7;
    void* pLocal8;
    void* pLocal9;
    void* pLocal10;
    int result;
    switch (sub_00000001404E3210(sub_00000001404E3220(options, sub_00000001404E41B0(4, 2))))
    {
    case 0:
    default:
        sub_00000001405E4320(&tLocal6, (void*)in, (void*)(in + n));
        sub_00000001416EE7B0(&tLocal5, out, &out[size]);
        result = sub_00000001436E9BF0(&tLocal6, &tLocal5, state, options);
        lengthIn = (long long)sub_00000001405E48A0(&tLocal6) - in;
        lengthOut = (short*)sub_00000001416F28F0(&tLocal5) - out;
        break;
    case 4:
        sub_00000001405FE8A0(&pLocal10, (void*)in);
        sub_00000001416EE7B0(&tLocal4, out, &out[size]);
        result = sub_00000001436E9670(&pLocal10, &tLocal4, state, options);
        lengthIn = (long long)sub_00000001406011B0(&pLocal10) - in;
        lengthOut = (short*)sub_00000001416F28F0(&tLocal4) - out;
        break;
    case 2:
        sub_00000001405E4320(&tLocal3, (void*)in, (void*)(in + n));
        sub_00000001436EB610(&pLocal8, &lengthOut);
        result = sub_00000001436E9930(&tLocal3, &pLocal8, state, options);
        lengthIn = (long long)sub_00000001405E48A0(&tLocal3) - in;
        break;
    case 6:
        sub_00000001405FE8A0(&pLocal9, (void*)in);
        sub_00000001436EB640(&pLocal7, &lengthOut);
        result = sub_00000001436E93B0(&pLocal9, &pLocal7, state, options);
        lengthIn = (long long)sub_00000001406011B0(&pLocal9) - in;
    }
    if (sub_00000001404E3220(options, 8) == 8)
    {
        if (sub_00000001404E3220(options, 2) != 2)
            out[lengthOut] = 0;
        ++lengthOut;
    }
    if (produced)
        *produced = lengthOut;
    if (consumed)
        *consumed = lengthIn;
    return result;
}

}
namespace dbg_1436EB010 {
static __forceinline int sub_00000001436EB090(long long a0, long long a1, short* a2, long long a3, long long* a4, long long* a5, unsigned int* a6, int a7) { return dbg_1436EB090::sub_00000001436EB090((long long)a0, (long long)a1, (short*)a2, (long long)a3, (long long*)a4, (long long*)a5, (unsigned int*)a6, a7); }

static __forceinline int sub_00000001436EB010(long long in, long long n, void* out, long long size, void* produced, void* consumed, void* state, int options)
{
    return sub_00000001436EB090(in, n, (short*)out, size, (long long*)produced, (long long*)consumed, (unsigned int*)state, options);
}

}
namespace dbg_140367A90 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000149D2B8B8;

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_0000000149D2B8B8;
}

}
namespace dbg_143AAEA00 {
int sub_0000000143A765A0(void*, void*, void*, void*, void*, void*);

static __forceinline int sub_0000000143AAEA00(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6)
{
    return sub_0000000143A765A0(pArg1, pArg2, pArg3, pArg4, pArg5, pArg6);
}

}
namespace dbg_140367AA0 {
typedef char* sub_0000000140367AA0_Args;

static __forceinline void* sub_0000000140367A90() { return (void*)dbg_140367A90::GetGlobalInitParams(); }
static __forceinline int sub_0000000143AAEA00(unsigned long long a0, char* a1, unsigned long long a2, const char* a3, void* a4, sub_0000000140367AA0_Args a5) { return dbg_143AAEA00::sub_0000000143AAEA00((void*)(unsigned long long)a0, (void*)a1, (void*)(unsigned long long)a2, (void*)a3, (void*)a4, (void*)&a5); }

static __forceinline int sub_0000000140367AA0(char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_0000000140367AA0_Args args)
{
    int nResult = sub_0000000143AAEA00(*static_cast<unsigned long long*>(sub_0000000140367A90()) | 1, pBuffer, nCount, pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}

}
namespace dbg_142A0F870 {
static __forceinline int sub_0000000140367AA0(void* a0, void* a1, void* a2, bool a3, void* a4) { return (int)dbg_140367AA0::sub_0000000140367AA0((char*)a0, (unsigned long long)(unsigned long long)a1, (const char*)a2, (void*)(unsigned long long)a3, *(dbg_140367AA0::sub_0000000140367AA0_Args*)a4); }

static __forceinline int _vsnprintf(void* p1, void* p2, void* p3, void* p4)
{
    return (int)sub_0000000140367AA0(p1, p2, p3, false, p4);
}

}
namespace dbg_1437E1BC0 {
static __forceinline int sub_0000000140367AA0(char* a0, unsigned long long a1, char const* a2, void* a3, char* a4) { return dbg_140367AA0::sub_0000000140367AA0((char*)a0, (unsigned long long)a1, (const char*)a2, (void*)a3, *(dbg_140367AA0::sub_0000000140367AA0_Args*)a4); }

static __forceinline int sub_00000001437E1BC0(void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140367AA0((char*)pArg1, -1, (char const*)pArg2, nullptr, (char*)pArg3);
}

}
namespace dbg_1437DF830 {
struct Object_1437DF830;
struct Object_1437DF830
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_0000000142A0F870(void* a0, void* a1, void* a2, void* a3) { return (int)dbg_142A0F870::_vsnprintf((void*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline int sub_00000001437E1BC0(void* a0, void* a1, void* a2) { return dbg_1437E1BC0::sub_00000001437E1BC0((void*)a0, (void*)a1, (void*)a2); }

static __forceinline unsigned long long InternalVPrintf(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    switch ((long long)pArg2)
    {
    case 2147483647:
        return (long long)sub_00000001437E1BC0(pArg1, pArg3, pArg4);
    case 0:
        return 0;
    default:
    {
        unsigned long long nLocal1 = (long long)sub_0000000142A0F870(pArg1, pArg2, pArg3, pArg4);
        if ((void*)nLocal1 >= pArg2)
        {
            nLocal1 = (unsigned long long)((char*)pArg2 - 1);
            ((Object_1437DF830*)((char*)pArg1 + nLocal1))->n00 = 0;
        }
        return nLocal1;
    }
    }
}

}
namespace dbg_1437DD010 {
#define BC_ASSERT(...) ((void)0)
static __forceinline unsigned long long InternalVPrintf(void* a0, void* a1, void* a2, void* a3) { return (unsigned long long)dbg_1437DF830::InternalVPrintf((void*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline unsigned long SStrVPrintf(char* dest, unsigned long long nCount, const char* format, char* args)
{
    BC_ASSERT(dest);
    BC_ASSERT(format);
    unsigned long long result = InternalVPrintf(dest, (void*)nCount, (void*)format, args);
    BC_ASSERT((result) <= 0x7FFFFFFF);
    return (unsigned long)result;
}
#undef BC_ASSERT
}
namespace dbg_1436E9120 {
struct Object_1436E9120;
struct sub_000000014033A950_Object;
struct Object_1436E9120
{
    char _unk0x00[0x2000];
};

extern char g_000000014B07C210[];
extern char g_000000014B07C220[];
static __forceinline void* sub_0000000140339D20(void* a0, void* a1) { return (void*)dbg_140339D20::sub_0000000140339D20((void**)a0, (void*)a1); }
static __forceinline void sub_000000014033A950(sub_000000014033A950_Object* a0) { dbg_14033A950::sub_000000014033A950((dbg_14033A950::sub_000000014033A950_Object*)a0); }
static __forceinline void* sub_00000001404E2980(void* a0) { return (void*)dbg_1404E2980::sub_00000001404E2980((int*)a0); }
static __forceinline int sub_00000001436EB010(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7) { return dbg_1436EB010::sub_00000001436EB010((long long)(unsigned long long)a0, (long long)(unsigned long long)a1, (void*)a2, (long long)(unsigned long long)a3, (void*)a4, (void*)a5, (void*)a6, a7); }
static __forceinline long long sub_00000001437DD010(char* a0, unsigned long long a1, char const* a2, char* a3) { return (long long)dbg_1437DD010::SStrVPrintf((char*)a0, (unsigned long long)a1, (const char*)a2, (char*)a3); }
extern "C" __declspec(dllimport) void OutputDebugStringW(void*);

static __forceinline void sub_00000001436E9120(void* pArg1, void* pArg2)
{
    void* pLocal1;
    sub_0000000140339D20(&pLocal1, g_000000014B07C210);
    sub_00000001437DD010(g_000000014B07C220, 0x8000, (char const*)pArg1, (char*)pArg2);
    int nLocal2;
    sub_00000001404E2980(&nLocal2);
    long long nLocal3 = 0;
    int nLocal4;
    do
    {
        Object_1436E9120 tLocal5;
        long long nLocal6;
        nLocal4 = sub_00000001436EB010((void*)((long long)g_000000014B07C220 + nLocal3), nullptr, &tLocal5, (void*)0x1000, nullptr, &nLocal6, &nLocal2, 13);
        nLocal3 += nLocal6;
        OutputDebugStringW(&tLocal5);
    } while (nLocal4 == 2);
    sub_000000014033A950((sub_000000014033A950_Object*)(&pLocal1));
}

}
namespace dbg_14033CA50 {
static __forceinline void sub_00000001436E9120(void* a0, void* a1) { dbg_1436E9120::sub_00000001436E9120((void*)a0, (void*)a1); }

static __forceinline void sub_000000014033CA50(void* pArg1, ...)
{
    va_list pLocal1;
    va_start(pLocal1, pArg1);
    sub_00000001436E9120(pArg1, pLocal1);
    va_end(pLocal1);
}

}
namespace dbg_1409A7A00 {
void sub_000000014033CA50(void* pObject);
#define atexit(...) ((void)0)
void sub_0000000145CCA848();
extern char g_0000000145CCA828[];

static __forceinline void sub_00000001409A7A00()
{
    sub_000000014033CA50(g_0000000145CCA828);
    atexit(sub_0000000145CCA848);
}
#undef atexit
}
namespace dbg_140B81580 {
struct Object_140B81580;
struct Object_140B81580
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};

static __forceinline unsigned char sub_0000000140B81580(Object_140B81580* pArg1, int nArg2, int nArg3)
{
    if (nArg2 < 0 || nArg2 >= pArg1->n08 || nArg3 < 0 || nArg3 >= pArg1->n0C)
        return 0;
    return 1;
}

}
namespace dbg_140B83880 {
#define BC_ASSERT_FAIL(text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140B83880;
struct Object_140B83880
{
    char _unk0x00[0x18];
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

static __forceinline void sub_00000001409A7A00() { dbg_1409A7A00::sub_00000001409A7A00(); }
void sub_00000001409AC000();
static __forceinline unsigned char sub_0000000140B81580(void* a0, int a1, int a2) { return (unsigned char)dbg_140B81580::sub_0000000140B81580((dbg_140B81580::Object_140B81580*)a0, a1, a2); }

static __forceinline bool sub_0000000140B83880(Object_140B83880* pArg1, int nArg2, int nArg3)
{
    if (!pArg1)
    {
        D2HALT_();
    }
    if (!pArg1->p18)
    {
        D2HALT_();
    }
    if (!pArg1->p20)
    {
        D2HALT_();
    }
    if (!sub_0000000140B81580(pArg1, nArg2, nArg3))
    {
        D2HALT_();
    }
    return true;
}
#undef BC_ASSERT_FAIL
#undef BC_ASSERT
}
namespace dbg_140B839C0 {
struct Object_140B839C0;
struct Object_140B839C0
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
    void* p20;                          // 0x20
};

static __forceinline void* sub_0000000140B839C0(Object_140B839C0* pArg1, int nArg2, int nArg3)
{
    return (void**)((void**)pArg1->p18 + ((int*)pArg1->p20)[nArg3]) + nArg2;
}

}
namespace dbg_140B818B0 {
#define BC_ASSERT_FAIL(text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void sub_00000001409A7A00() { dbg_1409A7A00::sub_00000001409A7A00(); }
void sub_00000001409AC000();
static __forceinline bool sub_0000000140B83880(void* a0, int a1, int a2) { return dbg_140B83880::sub_0000000140B83880((dbg_140B83880::Object_140B83880*)a0, a1, a2); }
static __forceinline void* sub_0000000140B839C0(void* a0, int a1, int a2) { return (void*)dbg_140B839C0::sub_0000000140B839C0((dbg_140B839C0::Object_140B839C0*)a0, a1, a2); }

static __forceinline void* sub_0000000140B818B0(void* pArg1, int nArg2, int nArg3)
{
    if (!sub_0000000140B83880(pArg1, nArg2, nArg3))
    {
        D2HALT_();
    }
    void** pLocal1 = (void**)sub_0000000140B839C0(pArg1, nArg2, nArg3);
    return *pLocal1;
}
#undef BC_ASSERT_FAIL
#undef BC_ASSERT
}
namespace dbg_140B62500 {
struct Object_140B62500;
struct Object_140B62500_1;
struct Object_140B62500_1
{
    char _unk0x00[0x18];
    Object_140B62500* p18;                  // 0x18
};
struct Object_140B62500
{
    char _unk0x00[0x58];
    unsigned char n58;                      // 0x58
};

static __forceinline void* sub_0000000140B818B0(void* a0, int a1, int a2) { return (void*)dbg_140B818B0::sub_0000000140B818B0((void*)a0, a1, a2); }

static __forceinline bool sub_0000000140B62500(Object_140B62500_1* pArg1, int nArg2, int nArg3)
{
    Object_140B62500* pLocal1 = pArg1->p18;
    long long nLocal2 = (long long)sub_0000000140B818B0(&pLocal1->n58, nArg2, nArg3);
    long long nLocal3 = nLocal2;
    return !(nLocal3 & 0x1B81);
}

}
namespace dbg_140B85230 {
struct Object_140B85230;
struct Object_140B85230_1;
struct Object_140B85230_1
{
    char _unk0x00[0x18];
    Object_140B85230* p18;                  // 0x18
};
struct Object_140B85230
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
    char _unk0x09[0x4F];
    unsigned char n58;                      // 0x58
    char _unk0x59[0x57];
    int nB0;                                // 0xB0
};

static __forceinline void* sub_0000000140B818B0(void* a0, int a1, int a2) { return (void*)dbg_140B818B0::sub_0000000140B818B0((void*)a0, a1, a2); }

static __forceinline void sub_0000000140B85230(Object_140B85230_1* pArg1, int nArg2, int* pArg3, int* pArg4)
{
    Object_140B85230* pLocal1 = pArg1->p18;
    int nLocal2 = nArg2;
    for (int nLocal3 = 1; nLocal3 < pLocal1->nB0 - 1; ++nLocal3)
    {
        void* pLocal4 = sub_0000000140B818B0(&pLocal1->n08, nLocal2, nLocal3);
        int nLocal5 = (int)pLocal4;
        long long nLocal6 = (long long)sub_0000000140B818B0(&pLocal1->n58, nLocal2, nLocal3);
        long long nLocal7 = nLocal6;
        int nLocal8 = (int)((unsigned long long)(nLocal7 & 0xF0000) >> 16);
        if (nLocal5 == 28 && nLocal8 == 1)
        {
            *pArg3 = nLocal2;
            *pArg4 = nLocal3;
            return;
        }
    }
    *pArg3 = -1;
    *pArg4 = -1;
}

}
namespace dbg_140B85170 {
struct Object_140B85170;
struct Object_140B85170_1;
struct Object_140B85170_1
{
    char _unk0x00[0x18];
    Object_140B85170* p18;                  // 0x18
};
struct Object_140B85170
{
    char _unk0x00[0xB0];
    int nB0;                                // 0xB0
};

static __forceinline void sub_0000000140B85230(void* a0, int a1, void* a2, void* a3) { dbg_140B85230::sub_0000000140B85230((dbg_140B85230::Object_140B85230_1*)a0, a1, (int*)a2, (int*)a3); }

static __forceinline void sub_0000000140B85170(Object_140B85170_1* pArg1, void* pArg2, void* pArg3)
{
    Object_140B85170* pLocal1 = pArg1->p18;
    int nLocal2 = pLocal1->nB0 / 2 - 1;
    sub_0000000140B85230(pArg1, nLocal2, pArg2, pArg3);
}

}
#define BC_ASSERT_FAIL(text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Input;
struct Object_140B8EA70;
struct Object_140B8EA70_1;
struct Object_140B8EA70_2;
struct Origin;
struct Point;
struct Object_140B8EA70_2
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    char _unk0x08[0x10];
};
struct Object_140B8EA70_1
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct Origin
{
    char _unk0x00[0x18];
    Object_140B8EA70* p18;                  // 0x18
    char _unk0x20[0x4];
    int n24;                                // 0x24
    int n28;                                // 0x28
};
struct Input
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
    char _unk0x09[0xF];
};
struct Point
{
    char _unk0x00[0x18];
};
struct Object_140B8EA70
{
    int n00;                                // 0x00
    char _unk0x04[0xA4];
    unsigned char nA8;                      // 0xA8
    char _unk0xA9[0x47];
    Object_140B8EA70_2 atF0[1];             // 0xF0
    char _unk0x108[0x108];
    Point at210[1];                         // 0x210
    char _unk0x228[0x78];
    Input at2A0[1];                         // 0x2A0
    char _unk0x2B8[0x78];
    int n330;                               // 0x330
};

extern int g_0000000141644EC8[];   // 0x0000000141644EC8
extern int g_0000000141644EE0[];   // 0x0000000141644EE0
static __forceinline void sub_00000001409A7A00() { dbg_1409A7A00::sub_00000001409A7A00(); }
void sub_00000001409AC000();
static __forceinline bool sub_0000000140B62500(void* a0, int a1, int a2) { return dbg_140B62500::sub_0000000140B62500((dbg_140B62500::Object_140B62500_1*)a0, a1, a2); }
static __forceinline void sub_0000000140B85170(void* a0, void* a1, void* a2) { dbg_140B85170::sub_0000000140B85170((dbg_140B85170::Object_140B85170_1*)a0, (void*)a1, (void*)a2); }
void sub_00000001402BE2E0(Origin*, Input*, Point*);   // 0x00000001402BE2E0

// 0x00000001402BE6C0
void sub_00000001402BE6C0(Origin* pArg1)
{
    Object_140B8EA70* pLocal1 = pArg1->p18;
    Object_140B8EA70_1* pLocal2 = (Object_140B8EA70_1*)(&pLocal1->nA8);
    int nLocal3 = -1;
    int nLocal4 = -1;
    if (pLocal1->n00 & 0x10)
        sub_0000000140B85170(pArg1, &nLocal3, &nLocal4);
    if (nLocal3 != -1)
    {
        int nLocal5 = pArg1->n24 + nLocal3 * 8 + 3;
        int nLocal6 = pArg1->n28 + nLocal4 * 8 + 3;
        for (int nLocal7 = 0; nLocal7 < pLocal1->n330; ++nLocal7)
        {
            if (pLocal1->atF0[nLocal7].n00 > nLocal5)
            {
                pLocal1->at2A0[nLocal7].n00 = nLocal5 + 8;
                pLocal1->at2A0[nLocal7].n04 = nLocal6;
                pLocal1->at2A0[nLocal7].n08 = 0;
            }
            else
            {
                pLocal1->at2A0[nLocal7].n00 = nLocal5;
                pLocal1->at2A0[nLocal7].n04 = nLocal6;
                pLocal1->at2A0[nLocal7].n08 = 2;
            }
        }
    }
    else
    {
        for (int nLocal8 = 0; nLocal8 < pLocal1->n330; ++nLocal8)
        {
            if (nLocal8 == 0)
            {
                int nLocal9 = 0;
                int nLocal10 = 0;
                int nLocal11 = 0;
                if (pLocal1->n330 == 1)
                {
                    nLocal9 = pLocal2->n08 / 2;
                    nLocal10 = pLocal2->n0C / 2;
                }
                else
                {
                    for (int nLocal12 = 0; nLocal12 < pLocal1->n330; ++nLocal12)
                    {
                        nLocal9 += pLocal1->atF0[nLocal12].n00 - pArg1->n24;
                        nLocal10 += pLocal1->atF0[nLocal12].n04 - pArg1->n28;
                    }
                    nLocal9 /= pLocal1->n330 << 3;
                    nLocal10 /= pLocal1->n330 << 3;
                }
                int nLocal13 = 0;
                while (nLocal11 < 8 && nLocal13 == 0)
                {
                    for (int nLocal14 = 0; nLocal14 < 4; ++nLocal14)
                    {
                        nLocal3 = nLocal9 + nLocal11 * g_0000000141644EC8[nLocal14];
                        nLocal4 = nLocal10 + nLocal11 * g_0000000141644EE0[nLocal14];
                        if (nLocal3 < 0 || nLocal3 >= pLocal2->n08 || nLocal4 < 0 || nLocal4 >= pLocal2->n0C)
                            continue;
                        if (sub_0000000140B62500(pArg1, nLocal3, nLocal4))
                        {
                            nLocal13 = 1;
                            break;
                        }
                    }
                    ++nLocal11;
                }
                if ((nLocal11 < 8 ? 1 : 0) == 0)
                {
                    D2HALT_();
                }
                pLocal1->at2A0[nLocal8].n00 = pArg1->n24 + nLocal3 * 8 + 3;
                pLocal1->at2A0[nLocal8].n04 = pArg1->n28 + nLocal4 * 8 + 3;
                pLocal1->at2A0[nLocal8].n08 = 4;
            }
            else
            {
                pLocal1->at2A0[nLocal8].n00 = pLocal1->at2A0[0].n00;
                pLocal1->at2A0[nLocal8].n04 = pLocal1->at2A0[0].n04;
                pLocal1->at2A0[nLocal8].n08 = 4;
            }
        }
    }
    for (int nLocal15 = 0; nLocal15 < pLocal1->n330; ++nLocal15)
    {
        sub_00000001402BE2E0(pArg1, &pLocal1->at2A0[nLocal15], &pLocal1->at210[nLocal15]);
    }
}
