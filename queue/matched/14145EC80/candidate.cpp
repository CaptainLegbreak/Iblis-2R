struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

int sub_000000014144F570();   // 0x000000014144F570

struct Rate_14145EC80
{
    double fPerItem;                        // 0x00
    unsigned long long nItems;              // 0x08
};

struct Guarded_14145EC80
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Rate_14145EC80 tRate;                   // 0x08

    Rate_14145EC80 Get()
    {
        AcquireSRWLockExclusive(&tLock);
        Rate_14145EC80 tCopy = tRate;
        ReleaseSRWLockExclusive(&tLock);
        return tCopy;
    }
};

struct Total_14145EC80
{
    unsigned long long nValue;              // 0x00
    Total_14145EC80(unsigned long long n) : nValue(n) {}
};

struct Counters_14145EC80
{
    char pad000[0x100];
    Guarded_14145EC80 tFirst;               // 0x100
    Guarded_14145EC80 tSecond;              // 0x118

    Total_14145EC80 Total(int nWhich);
};

inline unsigned long long Product_14145EC80(const Rate_14145EC80& t)
{
    return (long long)((double)t.nItems * t.fPerItem);
}

// The total of one of the two counters: how many items, times what each one stands for.
// 0x000000014145EC80
Total_14145EC80 Counters_14145EC80::Total(int nWhich)
{
    switch (nWhich)
    {
    case 0:
        return Product_14145EC80(tFirst.Get());
    case 1:
        return Product_14145EC80(tSecond.Get());
    default:
        if (sub_000000014144F570())
            sub_000000014144F570();
        return 0;
    }
}
