// Releases the object's handle, then drops its shared reference (destroying the shared state on the last one).

extern "C" long __cdecl _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1404D4DE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void DecWeak()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }
};

struct Inner_1404D4DE0
{
    char aUnk00[0x10];
    void* pHandle;                          // 0x10
};

struct Holder_1404D4DE0
{
    char aUnk00[0x10];
    Inner_1404D4DE0* pInner;                // 0x10
    RefCount_1404D4DE0* pRef;               // 0x18
};

void sub_0000000140C028C0(void* pHandle);   // 0x0000000140C028C0

// 0x00000001404D4DE0
void sub_00000001404D4DE0(Holder_1404D4DE0* pHolder)
{
    sub_0000000140C028C0(pHolder->pInner->pHandle);
    RefCount_1404D4DE0* pRef = pHolder->pRef;
    if (pRef)
    {
        if (_InterlockedDecrement(&pRef->nUses) == 0)
        {
            pRef->Destroy();
            pRef->DecWeak();
        }
    }
}
