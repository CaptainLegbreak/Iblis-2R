extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_00000001407DBB70(void* pChild);   // 0x00000001407DBB70

// A counted reference whose object starts with its count.
struct Ref_140864C30
{
    long volatile* p;

    __forceinline Ref_140864C30& operator=(const Ref_140864C30& tOther)
    {
        long volatile* q = tOther.p;
        if (q != p)
        {
            if (p)
                sub_00000001407DBB70((void*)p);
            p = q;
            if (q)
                _InterlockedExchangeAdd(q, 1);
        }
        return *this;
    }
};

struct Block_140864C30
{
    unsigned long long a[4];
};

struct Record_140864C30
{
    unsigned long long n00;                 // 0x00
    Block_140864C30 t08;                    // 0x08
    Ref_140864C30 tRef28;                   // 0x28
    Ref_140864C30 tRef30;                   // 0x30
    Ref_140864C30 tRef38;                   // 0x38
    Ref_140864C30 tRef40;                   // 0x40
    Ref_140864C30 tRef48;                   // 0x48
    Ref_140864C30 tRef50;                   // 0x50
    Ref_140864C30 tRef58;                   // 0x58
    Ref_140864C30 tRef60;                   // 0x60

    Record_140864C30& operator=(const Record_140864C30& tOther);
};

// Copies a record: the plain header, then each counted reference.
// 0x0000000140864C30
Record_140864C30& Record_140864C30::operator=(const Record_140864C30& tOther) = default;
