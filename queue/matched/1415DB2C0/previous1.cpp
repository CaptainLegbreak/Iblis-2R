extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001415DB2C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1415DB2C0
{
    ~SharedPtr_1415DB2C0()
    {
        RefCount_00000001415DB2C0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001415DB2C0* pRefCount;       // 0x08
};

extern SharedPtr_1415DB2C0 g_0000000141EBD640;   // 0x0000000141EBD640

void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs called here with no argument (rcx is never set before the call)
void sub_000000014131FE00(void* pOwner, SharedPtr_1415DB2C0* pShared);   // 0x000000014131FE00

// Exit-time cleanup (stands for the compiler's atexit destructor): unregisters the shared object from its owner, then
// drops the global's shared reference.
// 0x00000001415DB2C0
void sub_00000001415DB2C0()
{
    void* pOwner = sub_000000014131BF80();
    sub_000000014131FE00(pOwner, &g_0000000141EBD640);
    g_0000000141EBD640.~SharedPtr_1415DB2C0();
}
