// Sets one value under the object's lock: takes the lock, stores the value, releases the lock.
struct sub_00000001413AFEC0_Lock
{
    virtual void Slot0();
    virtual void Acquire(int nMode);
    virtual void Release();
};

struct sub_00000001413AFEC0_Owner
{
    char unk0x00[0x18];
    sub_00000001413AFEC0_Lock* pLock;   // +0x18
    char unk0x20[0x28];
    void* pValue;                     // +0x48
};

struct sub_00000001413AFEC0_Guard
{
    sub_00000001413AFEC0_Lock* pLock;

    explicit sub_00000001413AFEC0_Guard(sub_00000001413AFEC0_Lock* pTarget) : pLock(pTarget)
    {
        pLock->Acquire(0);
    }
    ~sub_00000001413AFEC0_Guard()
    {
        pLock->Release();
    }
};

// 0x00000001413AFEC0
void sub_00000001413AFEC0(sub_00000001413AFEC0_Owner* pThis, void* pValue)
{
    sub_00000001413AFEC0_Guard tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
