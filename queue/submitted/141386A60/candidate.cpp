// Sets one value under the object's lock: takes the lock, stores the value, releases the lock.
struct sub_0000000141386A60_Lock
{
    virtual void Slot0();
    virtual void Acquire(int nMode);
    virtual void Release();
};

struct sub_0000000141386A60_Owner
{
    char unk0x00[0x40];
    sub_0000000141386A60_Lock* pLock;   // +0x40
    char unk0x48[0x18];
    void* pValue;                     // +0x60
};

struct sub_0000000141386A60_Guard
{
    sub_0000000141386A60_Lock* pLock;

    explicit sub_0000000141386A60_Guard(sub_0000000141386A60_Lock* pTarget) : pLock(pTarget)
    {
        pLock->Acquire(0);
    }
    ~sub_0000000141386A60_Guard()
    {
        pLock->Release();
    }
};

// 0x0000000141386A60
void sub_0000000141386A60(sub_0000000141386A60_Owner* pThis, void* pValue)
{
    sub_0000000141386A60_Guard tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
