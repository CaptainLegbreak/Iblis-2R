// Resets a shared pointer held at +0x28/+0x30 (and the field at +0x38), then drops the control block's use and weak
// counts the way the standard library's reference count does.
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1409B5700
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    unsigned long nUses;    // 0x08
    unsigned long nWeaks;   // 0x0C

    void DecWeak()
    {
        if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&nWeaks)) == 0)
            DeleteThis();
    }
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&nUses)) == 0)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct Holder_1409B5700
{
    char pad0[0x28];
    void* pObject;                    // 0x28
    RefCount_1409B5700* pRefCount;    // 0x30
    void* p38;                        // 0x38
};

// 0x00000001409B5700
void sub_00000001409B5700(Holder_1409B5700* pHolder)
{
    RefCount_1409B5700* pRefCount = pHolder->pRefCount;
    pHolder->p38 = 0;
    pHolder->pObject = 0;
    pHolder->pRefCount = 0;
    if (pRefCount)
        pRefCount->DecRef();
}
