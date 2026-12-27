// The Debug build's source for this function (Iblis-2R-Debug 0x143582B10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1404CC430 {
static __forceinline bool sub_00000001404CC430(unsigned int nArg1)
{
    return nArg1 >= 65 && nArg1 <= 90;
}

}
namespace dbg_1404CC470 {
static __forceinline bool sub_00000001404CC430(unsigned int a0) { return dbg_1404CC430::sub_00000001404CC430((unsigned int)a0); }

static __forceinline int sub_00000001404CC470(int nArg1)
{
    return sub_00000001404CC430(nArg1) ? nArg1 + 32 : nArg1;
}

}
namespace dbg_1405E4840 {
static __forceinline bool sub_00000001405E4840(int nArg1)
{
    return nArg1 == 32 || nArg1 == 9 || nArg1 == 10 || nArg1 == 11 || nArg1 == 12 || nArg1 == 13;
}

}
namespace dbg_143583EA0 {
static __forceinline bool bcIsWhitespace(int a0) { return dbg_1405E4840::sub_00000001405E4840(a0); }

static __forceinline void sub_0000000143583EA0(char** pArg1, char* pArg2)
{
    while (*pArg1 < pArg2 && bcIsWhitespace(**pArg1))
    {
        ++*pArg1;
    }
}

}
namespace dbg_143583F00 {
static __forceinline void sub_0000000143583EA0(void* a0, void* a1) { dbg_143583EA0::sub_0000000143583EA0((char**)a0, (char*)a1); }

static __forceinline bool sub_0000000143583F00(char** pArg1, char* pArg2, char* pArg3, unsigned char* pArg4, unsigned char* pArg5)
{
    *pArg4 = 0;
    *pArg5 = 0;
    sub_0000000143583EA0(pArg1, pArg2);
    if (*pArg1 >= pArg2)
        return false;
    *pArg3 = **pArg1;
    ++*pArg1;
    sub_0000000143583EA0(pArg1, pArg2);
    if (*pArg1 >= pArg2)
        return true;
    if (**pArg1 != 58)
        return false;
    *pArg4 = 1;
    ++*pArg1;
    sub_0000000143583EA0(pArg1, pArg2);
    if (*pArg1 < pArg2 && **pArg1 == 123)
    {
        *pArg5 = 1;
        ++*pArg1;
        sub_0000000143583EA0(pArg1, pArg2);
        if (*pArg1 >= pArg2)
            return false;
    }
    return true;
}

}
struct Object_143582B10;
struct Object_143582B10_1;
struct Object_143582B10
{
    int n00;                            // 0x00
};
struct Object_143582B10_1
{
    char n00;                           // 0x00
};

static __forceinline int sub_00000001404CC470(int a0) { return dbg_1404CC470::sub_00000001404CC470(a0); }
static __forceinline void sub_0000000143583EA0(char** a0, char* a1) { dbg_143583EA0::sub_0000000143583EA0((char**)a0, (char*)a1); }
static __forceinline bool sub_0000000143583F00(char** a0, char* a1, char* a2, unsigned char* a3, unsigned char* a4) { return dbg_143583F00::sub_0000000143583F00((char**)a0, (char*)a1, (char*)a2, (unsigned char*)a3, (unsigned char*)a4); }
bool sub_0000000140AD0830(char**, char*, unsigned char*, int*);   // 0x0000000140AD0830
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))
extern "C" unsigned long long strlen(const char*);

static __forceinline char* Skip_140AD1540(char* p, char* pEnd)
{
    while (p < pEnd && dbg_1405E4840::sub_00000001405E4840(*p))
        ++p;
    return p;
}

static __forceinline bool sub_0000000143583EFF(char** pArg1, char* pArg2, unsigned char* pArg5)
{
    sub_0000000143583EA0(pArg1, pArg2);
    if (*pArg1 >= pArg2)
        return true;
    if (**pArg1 != 58)
        return false;
    ++*pArg1;
    sub_0000000143583EA0(pArg1, pArg2);
    if (*pArg1 < pArg2 && **pArg1 == 123)
    {
        *pArg5 = 1;
        ++*pArg1;
        sub_0000000143583EA0(pArg1, pArg2);
        if (*pArg1 >= pArg2)
            return false;
    }
    return true;
}

// 0x0000000140AD1540
unsigned char sub_0000000140AD1540(char* szText, void* pArg2, Object_143582B10* pArg3)
{
    int nLocal1 = 1;
    int nLocal2 = 7;
    pArg3->n00 = 1;
    if (!pArg2)
    {
        pArg2 = (void*)(szText + strlen((const char*)szText));
    }
    char* pText = Skip_140AD1540(szText, (char*)pArg2);
    if (pText >= pArg2)
        return 3;
    char nLocal3 = *pText;
    ++pText;
    unsigned char nLocal5 = 0;
    if (!sub_0000000143583EFF(&pText, (char*)pArg2, &nLocal5))
        return 3;
    if (sub_00000001404CC470(nLocal3) != 99)
    {
        return 3;
    }
    unsigned char nLocal6 = 0;
    int nLocal7 = 0;
    if (!sub_0000000140AD0830(&pText, (char*)pArg2, &nLocal6, &nLocal7))
    {
        return 3;
    }
    if (nLocal6)
    {
        if ((unsigned int)nLocal7 < 1 || (unsigned int)nLocal7 > 7)
        {
            if (true)
            {
                LogRelease("tact", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\e_spec.cpp", 526, "Invalid encoding specifier: invalid BCn '%d'. The valid range is [%u, %u]", nLocal7, 1, 7);
            }
            return 3;
        }
        pArg3->n00 = nLocal7;
    }
    if (nLocal5)
    {
        if ((void*)pText >= pArg2 || ((Object_143582B10_1*)pText)->n00 != 125)
        {
            return 3;
        }
        ++pText;
        sub_0000000143583EA0(&pText, (char*)pArg2);
    }
    return (void*)pText == pArg2 ? (unsigned char)0 : (unsigned char)3;
}
