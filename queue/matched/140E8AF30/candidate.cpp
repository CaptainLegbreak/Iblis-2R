extern "C" void _mm_mfence();
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);

class SpinGuard_140E8AF30
{
public:
    SpinGuard_140E8AF30(void* pLock);   // 0x00000001408CD130
    ~SpinGuard_140E8AF30()
    {
        _mm_mfence();
        _InterlockedExchange(m_pLock, 0);
    }
    long volatile* m_pLock;
};

struct Pair_140E8AF30
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
};

struct Result_140E8AF30
{
    void* pValue;                   // 0x00
};

class Owner_140E8AF30
{
public:
    Result_140E8AF30 Apply(Pair_140E8AF30* pPair);   // 0x0000000140E8AF90
    char pad_0000[0x10];            // 0x00
    char aLock[0x8];                // 0x10
};

// 0x0000000140E8AF30
Owner_140E8AF30* sub_0000000140E8AF30(Owner_140E8AF30* pOwner, Pair_140E8AF30* pPair)
{
    if (!pPair->pFirst && !pPair->pSecond)
        return pOwner;
    Owner_140E8AF30* pSelf = pOwner;
    SpinGuard_140E8AF30 guard(pSelf->aLock);
    pSelf->Apply(pPair);
    return pOwner;
}
