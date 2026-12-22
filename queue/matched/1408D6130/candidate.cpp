extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_000000014084CCB0(void* pChild);   // 0x000000014084CCB0

// A counted reference whose object starts with its count.
struct Ref_1408D6130
{
    long volatile* p;

    __forceinline Ref_1408D6130& operator=(const Ref_1408D6130& tOther)
    {
        long volatile* q = tOther.p;
        if (q != p)
        {
            if (p)
                sub_000000014084CCB0((void*)p);
            p = q;
            if (q)
                _InterlockedExchangeAdd(q, 1);
        }
        return *this;
    }
};

struct Block_1408D6130
{
    unsigned long long a[4];
};

struct Record_1408D6130
{
    unsigned long long n00;                 // 0x00
    Block_1408D6130 t08;                    // 0x08
    Ref_1408D6130 tRef28;                   // 0x28
    Ref_1408D6130 tRef30;                   // 0x30
    Ref_1408D6130 tRef38;                   // 0x38
    Ref_1408D6130 tRef40;                   // 0x40
    Ref_1408D6130 tRef48;                   // 0x48
    Ref_1408D6130 tRef50;                   // 0x50
    Ref_1408D6130 tRef58;                   // 0x58
    Ref_1408D6130 tRef60;                   // 0x60

    Record_1408D6130& operator=(const Record_1408D6130& tOther);
};

// Copies a record: the plain header, then each counted reference.
// 0x00000001408D6130
Record_1408D6130& Record_1408D6130::operator=(const Record_1408D6130& tOther) = default;
