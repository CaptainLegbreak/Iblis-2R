extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

class Shared_1412B8A40
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Destroy();

    long nPad08;                    // 0x08
    long nRefCount;                 // 0x0C
};

struct Handle_1412B8A40
{
    void* pObject;                  // 0x00
    Shared_1412B8A40* pShared;      // 0x08
};

class Owner_1412B8A40
{
public:
    char pad000[0x258];             // 0x000
    void* pObject;                  // 0x258
    Shared_1412B8A40* pShared;      // 0x260

    void sub_00000001412B8A40(const Handle_1412B8A40* pHandle);
};

// Takes a counted reference to the handle's object and drops the old one.
// 0x00000001412B8A40
void Owner_1412B8A40::sub_00000001412B8A40(const Handle_1412B8A40* pHandle)
{
    void* pNewObject = pHandle->pObject;
    Shared_1412B8A40* pNewShared = pHandle->pShared;
    if (pNewShared)
        _InterlockedExchangeAdd(&pNewShared->nRefCount, 1);
    pObject = pNewObject;
    Shared_1412B8A40* pOldShared = pShared;
    pShared = pNewShared;
    if (pOldShared && _InterlockedExchangeAdd(&pOldShared->nRefCount, -1) == 1)
        pOldShared->Destroy();
}
