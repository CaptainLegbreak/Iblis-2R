extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140139350
{
    ~SharedPtr_140139350()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

extern const char g_0000000141725DF8[];   // 0x0000000141725DF8
struct Object_1413AACE0
{
    const void* pVtbl;                          // 0x00
    char unk0x08[0x10];
    SharedPtr_140139350 tShared;                // 0x18
};

// Destroys an object that holds a shared pointer: sets its vtable, then drops its use count, destroying the object and then dropping the weak count.
// 0x00000001413AACE0
void sub_00000001413AACE0(Object_1413AACE0* pObject)
{
    pObject->pVtbl = g_0000000141725DF8;
    pObject->tShared.~SharedPtr_140139350();
}
