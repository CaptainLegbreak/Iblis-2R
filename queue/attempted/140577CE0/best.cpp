// Swaps elements i and j of a vector of 0x20-byte hash maps by moving through a temporary: each move takes over
// the buckets and the count and empties the source; each assignment first clears the target.

struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710

struct Map_140545710
{
    unsigned long long nBuckets;        // 0x00
    void** ppBuckets;                   // 0x08
    unsigned long long nCount;          // 0x10
    float fMaxLoad;                     // 0x18

    Map_140545710(Map_140545710&& tOther)
    {
        nBuckets = tOther.nBuckets;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        ppBuckets = tOther.ppBuckets;
        tOther.nCount = 0;
        tOther.ppBuckets = nullptr;
    }
    Map_140545710& operator=(Map_140545710&& tOther)
    {
        sub_0000000140545710(this);
        nBuckets = tOther.nBuckets;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        ppBuckets = tOther.ppBuckets;
        tOther.nCount = 0;
        tOther.ppBuckets = nullptr;
        return *this;
    }
    ~Map_140545710() { sub_0000000140545710(this); }
};

struct Owner_140577CE0
{
    char _unk0x00[0x38];
    Map_140545710* pFirst;              // 0x38
    Map_140545710* pLast;               // 0x40

    void Swap(unsigned long long i, unsigned long long j);
};

// 0x0000000140577CE0
void Owner_140577CE0::Swap(unsigned long long i, unsigned long long j)
{
    Map_140545710& rFirst = pFirst[i];
    Map_140545710& rSecond = pFirst[j];
    Map_140545710 tTemp(static_cast<Map_140545710&&>(rFirst));
    rFirst = static_cast<Map_140545710&&>(rSecond);
    rSecond = static_cast<Map_140545710&&>(tTemp);
}
