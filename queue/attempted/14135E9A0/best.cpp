// Unregisters the object's handle from the current owner, then drops the handle's shared reference
// (std::shared_ptr release: uses, then weak count).
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

class RefCount_14135E9A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    void Decref()
    {
        if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&nUses)) == 0)
        {
            Destroy();
            Decwref();
        }
    }

    void Decwref()
    {
        if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&nWeaks)) == 0)
            DeleteThis();
    }

    unsigned long nUses;                    // 0x08
    unsigned long nWeaks;                   // 0x0C
};

struct SharedPtr_14135E9A0
{
    ~SharedPtr_14135E9A0()
    {
        if (pRef)
            pRef->Decref();
    }

    void* pObject;                          // 0x00
    RefCount_14135E9A0* pRef;               // 0x08
};

void* sub_000000014131BF80(void* pObject);   // 0x000000014131BF80
void sub_000000014131FE00(void* pOwner, SharedPtr_14135E9A0* pHandle);   // 0x000000014131FE00

class Object_14135E9A0
{
public:
    ~Object_14135E9A0();

    char pad00[0x10];
    SharedPtr_14135E9A0 tHandle;            // 0x10
};

// 0x000000014135E9A0
Object_14135E9A0::~Object_14135E9A0()
{
    void* pOwner = sub_000000014131BF80(this);
    sub_000000014131FE00(pOwner, &tHandle);
}
