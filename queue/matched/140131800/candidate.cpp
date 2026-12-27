// The Debug build's source for this function (Iblis-2R-Debug 0x1405E0170) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <stddef.h>
extern "C" size_t strlen(const char*);
extern "C" void* memcpy(void*, const void*, size_t);
extern "C" char* strchr(char*, int);   // 0x00000001414E0E28
namespace dbg_140369570 {
extern int g_0000000141C7909C;   // 0x0000000141C7909C

static __forceinline int sub_0000000140369570()
{
    return g_0000000141C7909C;
}

}
namespace dbg_1403B7930 {
#define BC_ASSERT(...) ((void)0)
static __forceinline size_t SStrLen(const char* string)
{
    BC_ASSERT(string != nullptr);
    return strlen(string);
}
#undef BC_ASSERT
}
namespace dbg_1405E4770 {
#define BC_ASSERT(...) ((void)0)
struct Object_1405E4770;
struct Object_1405E4770
{
    char _unk0x00[0x1];
    unsigned char n01;                      // 0x01
};

static __forceinline void* sub_00000001405E4770(void* dest, void* source)
{
    BC_ASSERT(dest != nullptr);
    BC_ASSERT(source != nullptr);
    Object_1405E4770* pLocal1 = (Object_1405E4770*)strlen((const char*)source);
    memcpy(dest, source, (unsigned long long)(&pLocal1->n01));
    return pLocal1;
}
#undef BC_ASSERT
}
namespace dbg_143776370 {
struct Object_143776370;
struct Object_143776370
{
    char n00;                           // 0x00
};

static __forceinline void* sub_0000000143776370(void* pArg1, unsigned long long nArg2)
{
    unsigned long long nLocal1 = (unsigned long long)pArg1;
    void* pLocal2 = (char*)pArg1 + nArg2;
    while ((void*)nLocal1 < pLocal2 && ((Object_143776370*)nLocal1)->n00)
    {
        ++nLocal1;
    }
    return (void*)(nLocal1 - (long long)pArg1);
}

}
namespace dbg_143776AD0 {
struct Object_143776AD0;
struct Object_143776AD0
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_0000000143776370(void* a0, void* a1) { return (void*)dbg_143776370::sub_0000000143776370((void*)a0, (unsigned long long)(unsigned long long)a1); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

static __forceinline void* bcStrNCopy(void* pArg1, unsigned long long nArg2, void* pArg3, void* pArg4)
{
    pArg4 = sub_0000000143776370(pArg3, pArg4);
    if (nArg2 > 0)
    {
        --nArg2;
        unsigned long long nLocal1 = pArg4 < (void*)nArg2 ? (unsigned long long)pArg4 : nArg2;
        memcpy(pArg1, pArg3, nLocal1);
        ((Object_143776AD0*)((char*)pArg1 + nLocal1))->n00 = 0;
    }
    return pArg4;
}

}
namespace dbg_1405E4700 {
#define BC_ASSERT(...) ((void)0)
static __forceinline void* sub_00000001405E4700(void* string, int nArg2)
{
    BC_ASSERT(string != nullptr);
    return (void*)strchr((char*)string, nArg2);
}
#undef BC_ASSERT
}
namespace dbg_1437DE180 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void* sub_00000001405E4700(void* a0, int a1) { return (void*)dbg_1405E4700::sub_00000001405E4700((void*)a0, a1); }

static __forceinline void sub_00000001437DE180(char** string, char* buffer, long long bufferchars, void* whitespace, int* quoted)
{
    BC_ASSERT(string);
    BC_ASSERT_TEXT(*string, "*string");
    BC_ASSERT(buffer || !bufferchars);
    BC_ASSERT(whitespace);
    int checkquotes = sub_00000001405E4700(whitespace, 34) ? 1 : 0;
    int inquotes = 0;
    int usedquotes = 0;
    char* currsource = *string;
    while (*currsource && sub_00000001405E4700(whitespace, *currsource))
    {
        if (checkquotes != 0 && *currsource == 34)
        {
            usedquotes = 1;
            inquotes = inquotes == 0 ? 1 : 0;
            ++currsource;
            if (inquotes != 0)
                break;
        }
        else
            ++currsource;
    }
    unsigned int destchars = 0;
    char cLocal6;
    while (cLocal6 = *currsource)
    {
        if (checkquotes != 0 && cLocal6 == 34)
        {
            if (destchars != 0 && inquotes == 0)
                break;
            usedquotes = 1;
            inquotes = inquotes == 0 ? 1 : 0;
            ++currsource;
            if (inquotes == 0)
                break;
        }
        else if (inquotes != 0 || !sub_00000001405E4700(whitespace, cLocal6))
        {
            if ((unsigned long long)(destchars + 1) < bufferchars)
            {
                buffer[(unsigned long long)destchars] = cLocal6;
                ++destchars;
            }
            ++currsource;
        }
        else
        {
            ++currsource;
            break;
        }
    }
    if ((unsigned long long)destchars < bufferchars)
        buffer[(unsigned long long)destchars] = 0;
    *string = currsource;
    if (quoted)
        *quoted = usedquotes;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
struct Object_1405E0170;
struct Object_1405E0170_1;
struct Object_1405E0170_2;
struct Object_1405E0170_3;
struct Object_1405E0170_4;
struct Object_1405E0170_5;
struct Object_1405E0170
{
    void* p00;                          // 0x00
};
struct Object_1405E0170_1
{
    void* p00;                          // 0x00
    unsigned short n08;                 // 0x08
    char _unk0x0A[0x2];
    int n0C;                            // 0x0C
    int n10;                            // 0x10
    char _unk0x14[0x4];
};
struct Object_1405E0170_2
{
    unsigned char n00;                  // 0x00
};
struct Object_1405E0170_3
{
    char n00;                           // 0x00
};
struct Object_1405E0170_4
{
    void* _unk0x00[34];
};
struct Object_1405E0170_5
{
    char _unk0x00[0x1];
    char a01[1];
};

extern char g_00000001418FAB48[];   // 0x00000001418FAB48
static __forceinline int sub_0000000140369570() { return dbg_140369570::sub_0000000140369570(); }
static __forceinline unsigned long long SStrLen(char const* a0) { return (unsigned long long)dbg_1403B7930::SStrLen((const char*)a0); }
int sub_00000001414E8050(char const*, char const*, unsigned long long);   // 0x00000001414E8050
static __forceinline int Call_sub_00000001414E8050(void* a0, void* a1, unsigned long long a2) { return (int)sub_00000001414E8050((char const*)a0, (char const*)a1, (unsigned long long)a2); }
static __forceinline void* sub_00000001405E4770(void* a0, void* a1) { return (void*)dbg_1405E4770::sub_00000001405E4770((void*)a0, (void*)a1); }
static __forceinline void* bcStrNCopy(void* a0, unsigned long long a1, void* a2, void* a3) { return (void*)dbg_143776AD0::bcStrNCopy((void*)a0, (unsigned long long)a1, (void*)a2, (void*)a3); }
static __forceinline void sub_00000001437DE180(char** a0, char* a1, long long a2, void* a3, int* a4) { dbg_1437DE180::sub_00000001437DE180((char**)a0, (char*)a1, (long long)a2, (void*)a3, (int*)a4); }

// 0x0000000140131800
int sub_0000000140131800(Object_1405E0170* pArg1, Object_1405E0170_2* pArg2, void* pArg3)
{
    char aLocal2[256];
    void* pLocal1 = &aLocal2[0];
    ((unsigned char*)pArg3)[0] = 0;
    bcStrNCopy(pLocal1, 256, pArg1->p00, (void*)256);
    unsigned long long nLocal3 = SStrLen((char const*)pLocal1);
    unsigned long long nLocal4 = 0;
    for (; nLocal4 < 2; ++nLocal4)
    {
        unsigned long long nLocal5 = SStrLen((char const*)((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].p00);
        if (!((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].n10 && !sub_0000000140369570())
        {
            continue;
        }
        if (((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].n08 == 3)
        {
            if (nLocal3 >= nLocal5 && !Call_sub_00000001414E8050(pLocal1, ((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].p00, nLocal5))
            {
                pArg2->n00 = *(unsigned char*)&((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].n08;
                return 1;
            }
        }
        else
        {
            if (nLocal3 > nLocal5 && !Call_sub_00000001414E8050(pLocal1, ((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].p00, nLocal5) && ((Object_1405E0170_3*)((char*)pLocal1 + nLocal5))->n00)
            {
                pLocal1 = (char*)pLocal1 + nLocal5;
                if (((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].n0C)
                {
                    char tLocal6[272];
                    sub_00000001437DE180((char**)(&pLocal1), (char*)(&tLocal6), 256, (void*)" ", 0);
                    if (!strlen((const char*)pLocal1))
                    {
                        return 0;
                    }
                    if (strlen((const char*)(&tLocal6)) >= 50)
                    {
                        return 0;
                    }
                    sub_00000001405E4770(pArg3, &tLocal6);
                    Object_1405E0170_5* pLocal7 = (Object_1405E0170_5*)((long long)pArg1->p00 + nLocal5);
                    pArg1->p00 = &pLocal7->a01[strlen((const char*)(&tLocal6))];
                }
                else
                {
                    pArg1->p00 = (void*)((long long)pArg1->p00 + nLocal5);
                    pLocal1 = (char*)pLocal1 + nLocal5;
                }
                pArg2->n00 = *(unsigned char*)&((Object_1405E0170_1*)g_00000001418FAB48)[nLocal4].n08;
                return 1;
            }
        }
    }
    return 0;
}
