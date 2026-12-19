// The engine string (MSVC basic_string layout with the engine allocator): appends, growing by half when full.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
void* sub_00000001407C3B00(unsigned long long);   // 0x00000001407C3B00
void sub_00000001407C3A90(void*, unsigned long long);   // 0x00000001407C3A90
namespace std {
 [[noreturn]] void _Xlen_string(); // 0x00000001407C20B0
}

struct String_1407C44D0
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
    String_1407C44D0& ReallocateGrowBy(unsigned long long nIncrease, Fn fn, Args... args)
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

    void PushBack(char c)
    {
        const unsigned long long nOldSize = nSize;
        if (nOldSize < nRes)
        {
            nSize = nOldSize + 1;
            char* p = Ptr();
            p[nOldSize] = c;
            p[nOldSize + 1] = 0;
            return;
        }
        ReallocateGrowBy(1,
            [](char* pNew, const char* pOld, unsigned long long nOld, char c2) {
                memcpy(pNew, pOld, nOld);
                pNew[nOld] = c2;
                pNew[nOld + 1] = 0;
            }, c);
    }
};

// 0x00000001407C44D0
void sub_00000001407C44D0(String_1407C44D0* pThis, char c)
{
    pThis->PushBack(c);
}
