extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140167830
{
    ~SharedPtr_140167830()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

extern const char g_0000000141812C68[];   // 0x0000000141812C68
struct Object_141439B10
{
    const void* pVtbl;                          // 0x00
    char unk0x08[0x10];
    SharedPtr_140167830 tShared;                // 0x18
};

// Destroys an object that holds a shared pointer: sets its vtable, then drops its use count, destroying the object and then dropping the weak count.
// 0x0000000141439B10
void sub_0000000141439B10(Object_141439B10* pObject)
{
    pObject->pVtbl = g_0000000141812C68;
    pObject->tShared.~SharedPtr_140167830();
}
