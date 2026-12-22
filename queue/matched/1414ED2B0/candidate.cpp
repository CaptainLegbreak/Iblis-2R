struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct Rate_1414ED2B0
{
    double fPerItem;                        // 0x00
    unsigned long long nItems;              // 0x08
};

struct Guarded_1414ED2B0
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Rate_1414ED2B0 tRate;                   // 0x08

    Rate_1414ED2B0 Get()
    {
        AcquireSRWLockExclusive(&tLock);
        Rate_1414ED2B0 tCopy = tRate;
        ReleaseSRWLockExclusive(&tLock);
        return tCopy;
    }
};

struct Total_1414ED2B0
{
    unsigned long long nValue;              // 0x00
    Total_1414ED2B0(unsigned long long n) : nValue(n) {}
};

struct Counters_1414ED2B0
{
    char pad000[0x100];
    Guarded_1414ED2B0 tFirst;               // 0x100
    Guarded_1414ED2B0 tSecond;              // 0x118

    Total_1414ED2B0 Total(int nWhich);
};

inline unsigned long long Product_1414ED2B0(const Rate_1414ED2B0& t)
{
    return (long long)((double)t.nItems * t.fPerItem);
}

// The total of one of the two counters: how many items, times what each one stands for.
// 0x00000001414ED2B0
Total_1414ED2B0 Counters_1414ED2B0::Total(int nWhich)
{
    switch (nWhich)
    {
    case 0:
        return Product_1414ED2B0(tFirst.Get());
    case 1:
        return Product_1414ED2B0(tSecond.Get());
    default:
        if (sub_00000001414DDBA0())
            sub_00000001414DDBA0();
        return 0;
    }
}
