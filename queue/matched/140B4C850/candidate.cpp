// The Debug build's source for this function (Iblis-2R-Debug 0x14378E3C0) with the calls the Release build inlines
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
struct Object_14378E3C0;
struct Object_14378E3C0_1;
struct Object_14378E3C0_2;
struct Object_14378E3C0_3;
struct Object_14378E3C0_4;
struct Object_14378E3C0
{
    char n00;                           // 0x00
};
struct Object_14378E3C0_1
{
    char n00;                           // 0x00
};
struct Object_14378E3C0_2
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};
struct Object_14378E3C0_3
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};
struct Object_14378E3C0_4
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_00000001404CC470(int a0) { return dbg_1404CC470::sub_00000001404CC470(a0); }

// 0x0000000140B4C850
void sub_0000000140B4C850(Object_14378E3C0_2* dst, unsigned long long dstLen, Object_14378E3C0_3* path)
{
    void* dstEnd = (char*)dst + dstLen + -1;
    unsigned long long p = (unsigned long long)path;
    unsigned long long q = (unsigned long long)dst;
    void* elemStart = (void*)p;
    unsigned int depth = 0;
    unsigned int parentDepth = 0;
    for (;;)
    {
        int nLocal7 = ((Object_14378E3C0*)p)->n00;
        ++p;
        int c = nLocal7;
        if (c == 47 || c == 92 || !c)
        {
            unsigned long long elemEnd = p - 1;
            void* elemLen = (void*)(elemEnd - (long long)elemStart);
            unsigned char parent = 0;
            if (elemLen == (void*)1 && (char)((unsigned char*)elemStart)[0] == 46)
            {
                elemLen = 0;
            }
            else
            {
                if (elemLen == (void*)2 && (char)((unsigned char*)elemStart)[0] == 46 && (char)((unsigned char*)elemStart)[1] == 46)
                {
                    if (depth > 0)
                    {
                        elemLen = 0;
                        while ((void*)q > dst)
                        {
                            --q;
                            if (((Object_14378E3C0_1*)q)->n00 == 47)
                            {
                                break;
                            }
                        }
                        --depth;
                    }
                    parent = 1;
                }
            }
            if (elemLen > (void*)0 || (void*)q == dst || ((void*)q == &dst->n01 && (char)((unsigned char*)dst)[0] == 47) || !c)
            {
                if (elemStart == path && (void*)elemEnd == path && c)
                {
                    if ((void*)q < dstEnd)
                    {
                        ((Object_14378E3C0_1*)q)->n00 = 47;
                        ++q;
                    }
                }
                else
                {
                    if (elemStart == &path->n01 && (void*)elemEnd == &path->n01 && (void*)q == &dst->n01 && (char)((unsigned char*)dst)[0] == 47 && c)
                    {
                        if ((void*)q < dstEnd)
                        {
                            ((Object_14378E3C0_1*)q)->n00 = 47;
                            ++q;
                        }
                    }
                    else
                    {
                        if ((depth > 0 || parentDepth > 0) && (void*)q < dstEnd)
                        {
                            ((Object_14378E3C0_1*)q)->n00 = 47;
                            ++q;
                        }
                        unsigned long long i = 0;
                        for (; (void*)i < elemLen; ++i)
                        {
                            if ((void*)q < dstEnd)
                            {
                                ((Object_14378E3C0_1*)q)->n00 = (char)((Object_14378E3C0_4*)((char*)elemStart + i))->n00;
                                ++q;
                            }
                        }
                        if (elemLen)
                        {
                            if (parent)
                            {
                                ++parentDepth;
                            }
                            else
                            {
                                ++depth;
                            }
                        }
                    }
                }
            }
            elemStart = (void*)p;
        }
        if (!c)
        {
            break;
        }
    }
    ((Object_14378E3C0_1*)q)->n00 = 0;
    if ((char)((unsigned char*)dst)[0] && (char)((unsigned char*)dst)[1] == 58 && (char)((unsigned char*)dst)[2] == 47)
    {
        ((unsigned char*)dst)[0] = (unsigned char)sub_00000001404CC470((char)((unsigned char*)dst)[0]);
    }
}
