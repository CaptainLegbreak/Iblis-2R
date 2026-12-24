extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedDecrement, _InterlockedExchangeAdd)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_1404D9940
{
    virtual void Slot0();
    virtual void Slot8();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // Takes a use only while the count is non-zero (std::_Ref_count_base::_Incref_nz).
    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }

    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            auto value = _InterlockedExchangeAdd(&nWeaks, -1);
            if (value - 1 == 0)
                DeleteThis();
        }
    }
};

// A pointer locked from a weak reference: copying it clears it when the object has expired.
struct SharedPtr_1404D9940
{
    void* pObject;
    RefCount_1404D9940* pRefCount;

    SharedPtr_1404D9940(const SharedPtr_1404D9940& other)
    {
        pObject = other.pObject;
        pRefCount = other.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    ~SharedPtr_1404D9940()
    {
        if (pRefCount)
            pRefCount->Decref();
    }
};

struct Notified_1412C6E00
{
    virtual void Slot0();
    virtual bool Notify();                  // 0x08
};

struct Owner_1412C6E00;
void sub_00000001412C5F00(Owner_1412C6E00* pOwner);   // 0x00000001412C5F00
// iblis: differs this unit's own view of the types; same registers and sizes
const SharedPtr_1404D9940* sub_00000001412C5FA0(void* pTable, void* pKey);   // 0x00000001412C5FA0

struct Owner_1412C6E00
{
    char unk0x00[0xB8];
    char aTable[1];                         // 0xB8
};

struct Object_1412C6E00
{
    char unk0x00[0x8];
    unsigned long long nTarget;             // 0x08: the target, or a tagged pointer to it when bit 0 is set
    char unk0x10[0x30 - 0x10];
    char aKey[0x8];                         // 0x30
    Owner_1412C6E00* pOwner;                // 0x38
};

// Refreshes the owner, holds the shared entry for this object's key while it tells the target, then lets it go.
// 0x00000001412C6E00
int sub_00000001412C6E00(Object_1412C6E00* pThis)
{
    unsigned long long* pTarget = &pThis->nTarget;
    sub_00000001412C5F00(pThis->pOwner);
    auto& vRef = pThis->pOwner->aTable;
    {
        SharedPtr_1404D9940 tHold(*sub_00000001412C5FA0(vRef, pThis->aKey));
        if (*reinterpret_cast<const unsigned char*>(pTarget) & 1)
            pTarget = reinterpret_cast<unsigned long long*>(*pTarget & ~1ull);
        if (!reinterpret_cast<Notified_1412C6E00*>(pTarget)->Notify())
            return 0;
    }
    return 1;
}
