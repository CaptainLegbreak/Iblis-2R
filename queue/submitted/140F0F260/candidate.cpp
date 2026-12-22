extern "C" void _mm_mfence();
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);

class SpinGuard_140F0F260
{
public:
    SpinGuard_140F0F260(void* pLock);   // 0x000000014093E9A0
    ~SpinGuard_140F0F260()
    {
        _mm_mfence();
        _InterlockedExchange(m_pLock, 0);
    }
    long volatile* m_pLock;
};

struct Pair_140F0F260
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
};

struct Result_140F0F260
{
    void* pValue;                   // 0x00
};

class Owner_140F0F260
{
public:
    Result_140F0F260 Apply(Pair_140F0F260* pPair);   // 0x0000000140F0F2C0
    char pad_0000[0x10];            // 0x00
    char aLock[0x8];                // 0x10
};

// 0x0000000140F0F260
Owner_140F0F260* sub_0000000140F0F260(Owner_140F0F260* pOwner, Pair_140F0F260* pPair)
{
    if (!pPair->pFirst && !pPair->pSecond)
        return pOwner;
    Owner_140F0F260* pSelf = pOwner;
    SpinGuard_140F0F260 guard(pSelf->aLock);
    pSelf->Apply(pPair);
    return pOwner;
}
