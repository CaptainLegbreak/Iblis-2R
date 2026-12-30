// The Debug build's source for this function (Iblis-2R-Debug 0x143584050) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1405E4840 {
static __forceinline bool sub_00000001405E4840(int nArg1)
{
    return nArg1 == 32 || nArg1 == 9 || nArg1 == 10 || nArg1 == 11 || nArg1 == 12 || nArg1 == 13;
}

}
namespace dbg_1408DC050 {
static __forceinline bool bcIsDigit(unsigned int nArg1)
{
    return nArg1 >= 48 && nArg1 <= 57;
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
namespace dbg_140BBFFF0 {
static __forceinline void sub_0000000140BBFFF0(void* pArg1)
{
}

}
namespace dbg_1437B1E20 {
static __forceinline unsigned int sub_00000001437B1E20(char cArg1)
{
    if (cArg1 >= 48 && cArg1 <= 57)
        return cArg1 - 48;
    if (cArg1 >= 97 && cArg1 <= 122)
        return cArg1 - 87;
    if (cArg1 >= 65 && cArg1 <= 90)
        return cArg1 - 55;
    return -1;
}

}
namespace dbg_1437B09F0 {
static __forceinline void sub_0000000140BBFFF0(void* a0) { dbg_140BBFFF0::sub_0000000140BBFFF0((void*)a0); }
static __forceinline unsigned int sub_00000001437B1E20(char a0) { return dbg_1437B1E20::sub_00000001437B1E20(a0); }

static __forceinline int sub_00000001437B09F0(unsigned char c, unsigned char* s, void** end, int base, void* negate, unsigned char* rangeError)
{
    if (0)
        sub_0000000140BBFFF0(&negate);
    unsigned int result = 0;
    unsigned int accLimit = (unsigned int)-1 / base;
    unsigned int digitLimit = (unsigned int)-1 % base;
    for (;;)
    {
        const char k = (char)c;
        unsigned int digit;
        if (k >= 48 && k <= 57) digit = k - 48; else if (k >= 97 && k <= 122) digit = k - 87; else if (k >= 65 && k <= 90) digit = k - 55; else digit = (unsigned int)-1;
        if (digit >= base)
            break;
        if (result < accLimit || result == accLimit && digit <= digitLimit)
            result = result * base + digit;
        else
            *rangeError = 1;
        unsigned char nLocal5 = *s;
        ++s;
        c = nLocal5;
    }
    if (end)
        *end = (char*)s - 1;
    if (*rangeError)
        result = 0xFFFFFFFF;
    return result;
}

}
namespace dbg_1437B8940 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1437B7D00;
struct Object_1437B7D00_1;
struct Object_1437B7D00
{
    unsigned char n00;                  // 0x00
};
struct Object_1437B7D00_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_00000001405E4840(int a0) { return dbg_1405E4840::sub_00000001405E4840(a0); }
static __forceinline int sub_00000001437B09F0(unsigned char a0, unsigned char* a1, void** a2, int a3, unsigned char a4, unsigned char* a5, unsigned char a6) { return dbg_1437B09F0::sub_00000001437B09F0((unsigned char)a0, (unsigned char*)a1, (void**)a2, a3, (void*)(unsigned long long)a4, (unsigned char*)a5); }

static __forceinline int sub_00000001437B8940(unsigned long long s, void* end, int nArg3, Object_1437B7D00_1* outRangeError, unsigned char* f)
{
    BC_ASSERT_TEXT((!nArg3 || (nArg3 >= 2 && nArg3 <= 36)), "base == 0 || (base >= 2 && base <= 36)");
    unsigned char negate = 0;
    unsigned char nLocal2 = ((Object_1437B7D00*)s)->n00;
    ++s;
    char c = (char)nLocal2;
    *f = 1;
    while (sub_00000001405E4840(c))
    {
        unsigned char nLocal4 = ((Object_1437B7D00*)s)->n00;
        ++s;
        c = (char)nLocal4;
    }
    if (c == 45)
    {
        negate = 1;
    }
    if (c == 45 || c == 43)
    {
        unsigned char nLocal5 = ((Object_1437B7D00*)s)->n00;
        ++s;
        c = (char)nLocal5;
    }
    if (!nArg3)
    {
        if (c == 48)
        {
            if ((char)((unsigned char*)((void*)s))[0] == 120 || (char)((unsigned char*)((void*)s))[0] == 88)
            {
                c = (char)((unsigned char*)((void*)s))[1];
                s += 2;
                nArg3 = 16;
            }
            else
            {
                nArg3 = 8;
            }
        }
        else
        {
            nArg3 = 10;
        }
    }
    else
    {
        if (nArg3 == 16 && c == 48 && ((char)((unsigned char*)((void*)s))[0] == 120 || (char)((unsigned char*)((void*)s))[0] == 88))
        {
            c = (char)((unsigned char*)((void*)s))[1];
            s += 2;
        }
    }
    unsigned char rangeError = 0;
    unsigned char nLocal8;
    int result = sub_00000001437B09F0((unsigned char)c, (unsigned char*)s, (void**)end, nArg3, negate, &rangeError, nLocal8);
    if (outRangeError)
    {
        outRangeError->n00 = rangeError;
    }
    if (negate && !rangeError)
    {
        result = -result;
    }
    return result;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
static __forceinline bool bcIsWhitespace(int a0) { return dbg_1405E4840::sub_00000001405E4840(a0); }
static __forceinline bool bcIsDigit(unsigned int a0) { return dbg_1408DC050::bcIsDigit((unsigned int)a0); }
static __forceinline void sub_0000000143583EA0(void* a0, void* a1) { dbg_143583EA0::sub_0000000143583EA0((char**)a0, (char*)a1); }
static __forceinline int sub_00000001437B8940(void* a0, void* a1, int a2, void* a3, unsigned char* f) { return dbg_1437B8940::sub_00000001437B8940((unsigned long long)(unsigned long long)a0, (void*)a1, a2, (dbg_1437B8940::Object_1437B7D00_1*)a3, f); }

// __restrict, allowed with proof (owner, 2026-12-30). The cursor that pArg1 points to never overlaps the text, *pArg3 or *pArg4: the
// function has four calls (0x140AD1035, 0x140AD10C0 and 0x140AD1325 in 0x140AD0FF0, 0x140AD16A2 in 0x140AD1540) and its address is
// taken nowhere, and each call passes the addresses of three separate variables of its own stack frame (the cursor is the home
// slot or a local, pArg3 a byte, pArg4 an int), while the text is the caller's own argument.
// 0x0000000140AD0830
bool sub_0000000140AD0830(char** __restrict pArg1, char* pArg2, unsigned char* pArg3, int* pArg4)
{
    *pArg3 = 0;
    *pArg4 = 0;
    sub_0000000143583EA0(pArg1, pArg2);
    if (*pArg1 >= pArg2)
        return true;
    char* pLocal1 = *pArg1;
    for (; *pArg1 < pArg2; ++*pArg1)
    {
        if (bcIsDigit(**pArg1))
            continue;
        if (bcIsWhitespace(**pArg1) || **pArg1 == 44 || **pArg1 == 125)
            break;
        return false;
    }
    if ((long long)*pArg1 - (long long)pLocal1 > 0)
    {
        *pArg4 = sub_00000001437B8940(pLocal1, nullptr, 0, nullptr, pArg3);
    }
    sub_0000000143583EA0(pArg1, pArg2);
    if (*pArg1 < pArg2 && **pArg1 != 44 && **pArg1 != 125)
        return false;
    return true;
}
