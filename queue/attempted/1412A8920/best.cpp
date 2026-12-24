// The engine wide string: appends a run of one character, growing by half when full.
#include <cstring>
#include <cwchar>

void* sub_0000000140752F30(unsigned long long);   // 0x0000000140752F30
void sub_0000000140752EC0(void*, unsigned long long);   // 0x0000000140752EC0
[[noreturn]] void sub_0000000140751550();   // 0x0000000140751550
namespace std {
 [[noreturn]] void _Xlen_string(); // 0x0000000140751570
}

struct WString_1412A8920
{
    union
    {
        wchar_t aBuf[8];
        wchar_t* pPtr;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18

    static unsigned long long MaxSize() { return 0x7FFFFFFFFFFFFFFEull; }

    wchar_t* Ptr()
    {
        wchar_t* p = aBuf;
        if (nRes >= 8)
            p = pPtr;
        return p;
    }

    unsigned long long CalculateGrowth(unsigned long long nRequested) const
    {
        const unsigned long long nMasked = nRequested | 7;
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

    static void Fill(wchar_t* pFirst, unsigned long long nCount, wchar_t c)
    {
        for (; nCount > 0; --nCount, ++pFirst)
            *pFirst = c;
    }

    static wchar_t* Allocate(unsigned long long nCount)
    {
        if (nCount > 0x7FFFFFFFFFFFFFFFull)
            sub_0000000140751550();
        return static_cast<wchar_t*>(sub_0000000140752F30(nCount * sizeof(wchar_t)));
    }

    template <class Fn, class... Args>
    __forceinline WString_1412A8920& ReallocateGrowBy(unsigned long long nIncrease, Fn fn, Args... args)
    {
        const unsigned long long nOldSize = nSize;
        if (MaxSize() - nOldSize < nIncrease)
            std::_Xlen_string();
        const unsigned long long nNewSize = nOldSize + nIncrease;
        const unsigned long long nOldCapacity = nRes;
        const unsigned long long nNewCapacity = CalculateGrowth(nNewSize);
        wchar_t* pNew = Allocate(nNewCapacity + 1);
        nSize = nNewSize;
        nRes = nNewCapacity;
        if (nOldCapacity >= 8)
        {
            wchar_t* pOld = pPtr;
            fn(pNew, pOld, nOldSize, args...);
            sub_0000000140752EC0(pOld, nOldCapacity * sizeof(wchar_t) + sizeof(wchar_t));
            pPtr = pNew;
        }
        else
        {
            fn(pNew, aBuf, nOldSize, args...);
            pPtr = pNew;
        }
        return *this;
    }

    __forceinline WString_1412A8920& Append(unsigned long long nCount, wchar_t c)
    {
        const unsigned long long nOldSize = nSize;
        if (nCount <= nRes - nOldSize)
        {
            nSize = nOldSize + nCount;
            wchar_t* const pOld = Ptr();
            Fill(pOld + nOldSize, nCount, c);
            pOld[nOldSize + nCount] = 0;
            return *this;
        }
        return ReallocateGrowBy(nCount,
            [](wchar_t* pNew, const wchar_t* pOld, unsigned long long nOld, unsigned long long nCount2, wchar_t c2) {
                memcpy(pNew, pOld, nOld * sizeof(wchar_t));
                Fill(pNew + nOld, nCount2, c2);
                pNew[nOld + nCount2] = 0;
            }, nCount, c);
    }
};

// 0x00000001412A8920
WString_1412A8920* sub_00000001412A8920(WString_1412A8920* pString, unsigned long long nCount, wchar_t c)
{
    return &pString->Append(nCount, c);
}
