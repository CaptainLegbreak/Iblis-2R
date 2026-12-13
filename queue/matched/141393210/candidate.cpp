// Sets one value under the object's lock: takes the lock, stores the value, releases the lock.
struct sub_0000000141393210_Lock
{
    virtual void Slot0();
    virtual void Acquire(int nMode);
    virtual void Release();
};

struct sub_0000000141393210_Owner
{
    char unk0x00[0x10];
    sub_0000000141393210_Lock* pLock;   // +0x10
    char unk0x18[0x60];
    void* pValue;                     // +0x78
};

struct sub_0000000141393210_Guard
{
    sub_0000000141393210_Lock* pLock;

    explicit sub_0000000141393210_Guard(sub_0000000141393210_Lock* pTarget) : pLock(pTarget)
    {
        pLock->Acquire(0);
    }
    ~sub_0000000141393210_Guard()
    {
        pLock->Release();
    }
};

// 0x0000000141393210
void sub_0000000141393210(sub_0000000141393210_Owner* pThis, void* pValue)
{
    sub_0000000141393210_Guard tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
