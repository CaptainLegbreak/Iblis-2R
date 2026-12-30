extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// std::shared_ptr control block.
struct RefCount_14146FF00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct Text_14146FF00
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual int GetSize();                  // 0x40
    char pad08[0x28];
    unsigned int nFlags : 3;                // 0x30
    unsigned int bRaw : 1;
    bool IsRaw() const { return (*(const unsigned int*)((const char*)this + 0x30) >> 3) & 1; }
};
inline long Subtract_14146FF00(long volatile* p) { return _InterlockedExchangeAdd(p, -1); }
struct Ref_14146FF00
{
    void* pObject;
    RefCount_14146FF00* pRefCount;
    ~Ref_14146FF00()
    {
        if (pRefCount && Subtract_14146FF00(&pRefCount->nUses) == 1)
        {
            RefCount_14146FF00* p = pRefCount;
            p->Destroy();
            const long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (n - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};
struct Packet_14146FF00
{
    char pad00[0x88];
    int nBody;                              // 0x88
    char pad8C[0x64];
    Text_14146FF00* pHeader;                       // 0xF0

    Ref_14146FF00 Serialize();   // 0x000000014146F970
    long long GetSize();
};
inline int VarintSize(int n)
{
    if (static_cast<unsigned int>(n) < 0x80)
        return 1;
    if (static_cast<unsigned int>(n) < 0x4000)
        return 2;
    if (static_cast<unsigned int>(n) < 0x200000)
        return 3;
    return static_cast<unsigned int>(n) < 0x10000000 ? 4 : 5;
}

inline int Delimited(const int& n) { return n + VarintSize(n); }

// The bytes a packet takes: its header and body with a type byte and the length before them, or the header alone.
// 0x000000014146FF00
long long Packet_14146FF00::GetSize()
{
    Serialize();
    if (!pHeader->IsRaw())
    {
        const int nLength = Delimited(nBody) + 1;
        return nLength + pHeader->GetSize();
    }
    return pHeader->GetSize();
}
