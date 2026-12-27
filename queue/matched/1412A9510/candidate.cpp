// The Debug build's source for this function (Iblis-2R-Debug 0x14503C8B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_144B0BEA0 {
void* sub_0000000140752F30(unsigned long long);
void sub_0000000140752EC0(void*, unsigned long long);
namespace std {
 [[noreturn]] void _Xlen_string();
}

struct String_140753900
{
    union
    {
        char aBuf[16];
        char* pPtr;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18

    static unsigned long long MaxSize() { return 0x7FFFFFFFFFFFFFFFull; }

    char* Ptr()
    {
        char* p = aBuf;
        if (nRes >= 16)
            p = pPtr;
        return p;
    }

    unsigned long long CalculateGrowth(unsigned long long nRequested) const
    {
        const unsigned long long nMasked = nRequested | 15;
        const unsigned long long nMax = MaxSize();
        if (nMasked > nMax)
            return nMax;
        const unsigned long long nOld = nRes;
        if (nOld > nMax - nOld / 2)
            return nMax;
        const unsigned long long nGeometric = nOld + nOld / 2;
        if (nMasked < nGeometric)
            return nGeometric;
        return nMasked;
    }

    template <class Fn, class... Args>
    String_140753900& ReallocateGrowBy(unsigned long long nIncrease, Fn fn, Args... args)
    {
        const unsigned long long nOldSize = nSize;
        if (MaxSize() - nOldSize < nIncrease)
            std::_Xlen_string();
        const unsigned long long nNewSize = nOldSize + nIncrease;
        const unsigned long long nOldCapacity = nRes;
        const unsigned long long nNewCapacity = CalculateGrowth(nNewSize);
        char* pNew = static_cast<char*>(sub_0000000140752F30(nNewCapacity + 1));
        nSize = nNewSize;
        nRes = nNewCapacity;
        if (nOldCapacity >= 16)
        {
            char* pOld = pPtr;
            fn(pNew, pOld, nOldSize, args...);
            sub_0000000140752EC0(pOld, nOldCapacity + 1);
            pPtr = pNew;
        }
        else
        {
            fn(pNew, aBuf, nOldSize, args...);
            pPtr = pNew;
        }
        return *this;
    }

    void PushBack(char c);   // 0x0000000141064240
};

static __forceinline void sub_0000000144B0BEA0(String_140753900* pThis, char c)
{
    pThis->PushBack(c);
}

}
struct Object_14503C8B0;
struct Object_14503C8B0
{
    int* p00;                               // 0x00
    int n08;                                // 0x08
    char _unk0x0C[0x4];
    long long n10;                          // 0x10
    unsigned char n18;                      // 0x18
};

static __forceinline void* sub_0000000144B0BEA0(void* a0, unsigned char a1) { dbg_144B0BEA0::sub_0000000144B0BEA0((dbg_144B0BEA0::String_140753900*)a0, (char)a1); return (void*)0; }
struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001412A3000(sub_00000001402DD770_Stream*, char const*);   // 0x00000001412A3000
static __forceinline void* Call_sub_00000001412A3000(void* a0, void* a1) { return (void*)sub_00000001412A3000((sub_00000001402DD770_Stream*)a0, (char const*)a1); }

// 0x00000001412A9510
void* sub_00000001412A9510(void* pArg1, Object_14503C8B0* pArg2)
{
    int nLocal1 = 27;
    int nLocal2 = *pArg2->p00;
    --nLocal1;
    char szLocal3[27];
    szLocal3[nLocal1] = 0;
    if (pArg2->n08 & 1)
    {
        unsigned int nLocal4 = 4;
        do
        {
            --nLocal4;
            if (nLocal4 == 0)
            {
                --nLocal1;
                szLocal3[nLocal1] = 44;
                nLocal4 = 3;
            }
            if (0 != 1 && 0 - *pArg2->p00 > 0)
            {
                --nLocal1;
                szLocal3[nLocal1] = (char)(48 - nLocal2 % 10);
            }
            else
            {
                --nLocal1;
                szLocal3[nLocal1] = (char)(nLocal2 % 10 + 48);
            }
            nLocal2 /= 10;
        } while (nLocal2 != 0);
    }
    else
    {
        do
        {
            if (0 != 1 && 0 - *pArg2->p00 > 0)
            {
                --nLocal1;
                szLocal3[nLocal1] = (char)(48 - nLocal2 % 10);
            }
            else
            {
                --nLocal1;
                szLocal3[nLocal1] = (char)(nLocal2 % 10 + 48);
            }
            nLocal2 /= 10;
        } while (nLocal2 != 0);
    }
    if (0 != 1 && 0 - *pArg2->p00 > 0)
    {
        --nLocal1;
        szLocal3[nLocal1] = 45;
    }
    long long nLocal5 = pArg2->n10 - (27 - (long long)nLocal1) + 1;
    if (pArg2->n08 & 2)
    {
        Call_sub_00000001412A3000(pArg1, &szLocal3[nLocal1]);
        while (nLocal5-- > 0)
        {
            sub_0000000144B0BEA0(pArg1, pArg2->n18);
        }
    }
    else
    {
        while (nLocal5-- > 0)
        {
            sub_0000000144B0BEA0(pArg1, pArg2->n18);
        }
        Call_sub_00000001412A3000(pArg1, &szLocal3[nLocal1]);
    }
    return pArg1;
}
