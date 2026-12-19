// The engine string (MSVC basic_string layout with the engine allocator): appends, growing by half when full.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
void* sub_00000001407C3B00(unsigned long long);   // 0x00000001407C3B00
void sub_00000001407C3A90(void*, unsigned long long);   // 0x00000001407C3A90
namespace std {
 [[noreturn]] void _Xlen_string(); // 0x00000001407C20B0
}

struct String_140BC1380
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
    String_140BC1380& ReallocateGrowBy(unsigned long long nIncrease, Fn fn, Args... args)
    {
        const unsigned long long nOldSize = nSize;
        if (MaxSize() - nOldSize < nIncrease)
            std::_Xlen_string();
        const unsigned long long nNewSize = nOldSize + nIncrease;
        const unsigned long long nOldCapacity = nRes;
        const unsigned long long nNewCapacity = CalculateGrowth(nNewSize);
        char* pNew = static_cast<char*>(sub_00000001407C3B00(nNewCapacity + 1));
        nSize = nNewSize;
        nRes = nNewCapacity;
        if (nOldCapacity >= 16)
        {
            char* pOld = pPtr;
            fn(pNew, pOld, nOldSize, args...);
            sub_00000001407C3A90(pOld, nOldCapacity + 1);
            pPtr = pNew;
        }
        else
        {
            fn(pNew, aBuf, nOldSize, args...);
            pPtr = pNew;
        }
        return *this;
    }

    String_140BC1380& Append(const char* pData, unsigned long long nCount)
    {
        const unsigned long long nOldSize = nSize;
        if (nCount <= nRes - nOldSize)
        {
            nSize = nOldSize + nCount;
            char* pOld = Ptr();
            memcpy(pOld + nOldSize, pData, nCount);
            pOld[nOldSize + nCount] = 0;
            return *this;
        }
        return ReallocateGrowBy(nCount,
            [](char* pNew, const char* pOld, unsigned long long nOld, const char* pPtr2, unsigned long long nCount2) {
                memcpy(pNew, pOld, nOld);
                memcpy(pNew + nOld, pPtr2, nCount2);
                pNew[nOld + nCount2] = 0;
            }, pData, nCount);
    }
};

// 0x0000000140BC1380
String_140BC1380* sub_0000000140BC1380(String_140BC1380* pThis, const char* pData, unsigned long long nSize)
{
    return &pThis->Append(pData, nSize);
}
