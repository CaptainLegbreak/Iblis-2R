// iblis: eh:sc
struct Timer_141472A00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool IsActive();
    unsigned int n08;            // 0x08
    unsigned int nIdleSeconds;   // 0x0C
    unsigned int nActiveSeconds; // 0x10
    unsigned int n14;            // 0x14
    int nMisses;                 // 0x18
    long long nLastTime;         // 0x20, microseconds
};

// Returns true (and restarts the interval) once the active or idle interval has passed since the last time.
// 0x0000000141472A00
bool sub_0000000141472A00(Timer_141472A00* pThis, const long long* pNow)
{
    struct { long long v; } nElapsedHeld;   // non-original: a one-member struct decides the register
    nElapsedHeld.v = *pNow - pThis->nLastTime;
    Timer_141472A00* pSelf = pThis;
    if (pSelf->IsActive())
    {
        if (nElapsedHeld.v < (long long)pSelf->nActiveSeconds * 1000000)
            return false;
        pSelf->nMisses = 0;
    }
    else if (nElapsedHeld.v < (long long)pSelf->nIdleSeconds * 1000000)
        return false;
    pSelf->nLastTime = *pNow;
    return true;
}
