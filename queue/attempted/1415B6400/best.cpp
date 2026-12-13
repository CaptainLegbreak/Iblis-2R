extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1415B6400
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Destroy();
    virtual void DeleteThis();

    unsigned long nUses;                    // 0x08
    unsigned long nWeaks;                   // 0x0C

    void ReleaseWeak()
    {
        if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&nWeaks)) == 0)
            DeleteThis();
    }

    void Release()
    {
        if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&nUses)) == 0)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

extern RefCount_1415B6400* g_0000000141E28FC0;   // 0x0000000141E28FC0

// Destructor of a static shared pointer, registered with atexit (the compiler's ??__F function).
// 0x00000001415B6400
void sub_00000001415B6400()
{
    RefCount_1415B6400* pRef = g_0000000141E28FC0;
    if (pRef)
        pRef->Release();
}
