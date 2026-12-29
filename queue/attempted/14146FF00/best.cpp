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
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long n = _InterlockedExchangeAdd(&nWeaks, -1);
            if (n - 1 == 0)
                DeleteThis();
        }
    }
    __forceinline void ReleaseInner()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct Text_14146FF00
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual int GetSize();                  // 0x40
    bool IsRaw() const { return (nFlags >> 3) & 1; }
    char pad08[0x28];
    unsigned int nFlags;                    // 0x30
};
struct Ref_14146FF00
{
    void* pObject;
    RefCount_14146FF00* pRefCount;
    __forceinline ~Ref_14146FF00()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_14146FF00* p = pRefCount;
            p->Destroy();
            const long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (n - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};
inline int AddLength(int a, int b) { return a + b; }
inline int VarintSize(unsigned int n)
{
    if (static_cast<unsigned int>(n) < 0x80)
        return 1;
    if (static_cast<unsigned int>(n) < 0x4000)
        return 2;
    if (static_cast<unsigned int>(n) < 0x200000)
        return 3;
    return static_cast<unsigned int>(n) < 0x10000000 ? 4 : 5;
}
struct Packet_14146FF00
{
    char pad00[0x88];
    int nBody;                              // 0x88
    char pad8C[0x64];
    Text_14146FF00* pHeader;                       // 0xF0

    Ref_14146FF00 Serialize();   // 0x000000014146F970
    long long GetSize();
    int Total(int n) { const unsigned int m = n; return Total4(m, VarintSize(m)); }
    int Total4(int n, int nLength) { return pHeader->GetSize() + 1 + nLength + n; }
    static int Sum(int a, int b, int c) { return a + b + c; }
    int Total5(int nLength) { return pHeader->GetSize() + 1 + nBody + nLength; }
    int Total2(int n) { if ((unsigned)n < 0x80) return 1 + pHeader->GetSize() + n + 1; if ((unsigned)n < 0x4000) return 1 + pHeader->GetSize() + n + 2; if ((unsigned)n < 0x200000) return 1 + pHeader->GetSize() + n + 3; return 1 + pHeader->GetSize() + n + ((unsigned)n < 0x10000000 ? 4 : 5); }
    int Total3(int n) { const unsigned nLength = VarintSize(n); return 1u + pHeader->GetSize() + n + nLength; }
};

// The bytes a packet takes: its header and body with a type byte and the length before them, or the header alone.
// 0x000000014146FF00
long long Packet_14146FF00::GetSize()
{
    Serialize();
    if (!pHeader->IsRaw())
    {
        return Total(nBody);
    }
    return pHeader->GetSize();
}
