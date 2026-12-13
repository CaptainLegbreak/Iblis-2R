extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

class Shared_14133F500
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Destroy();

    long nPad08;                    // 0x08
    long nRefCount;                 // 0x0C
};

struct Handle_14133F500
{
    void* pObject;                  // 0x00
    Shared_14133F500* pShared;      // 0x08
};

class Owner_14133F500
{
public:
    char pad000[0x258];             // 0x000
    void* pObject;                  // 0x258
    Shared_14133F500* pShared;      // 0x260

    void sub_000000014133F500(const Handle_14133F500* pHandle);
};

// Takes a counted reference to the handle's object and drops the old one.
// 0x000000014133F500
void Owner_14133F500::sub_000000014133F500(const Handle_14133F500* pHandle)
{
    void* pNewObject = pHandle->pObject;
    Shared_14133F500* pNewShared = pHandle->pShared;
    if (pNewShared)
        _InterlockedExchangeAdd(&pNewShared->nRefCount, 1);
    pObject = pNewObject;
    Shared_14133F500* pOldShared = pShared;
    pShared = pNewShared;
    if (pOldShared && _InterlockedExchangeAdd(&pOldShared->nRefCount, -1) == 1)
        pOldShared->Destroy();
}
