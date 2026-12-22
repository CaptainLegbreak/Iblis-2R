extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_14084B940
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_14084B940() : pObject(nullptr), pRefCount(nullptr) {}
    Handle_14084B940(const Handle_14084B940& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Owner_14084B940
{
    char pad000[0x20];
    Handle_14084B940 t20;                   // 0x020
    char pad030[0x68 - 0x30];
    Handle_14084B940 t68;                   // 0x068
    char pad078[0xB0 - 0x78];
    Handle_14084B940 tB0;                   // 0x0B0
    char pad0C0[0xF8 - 0xC0];
    Handle_14084B940 tF8;                   // 0x0F8
    char pad108[0x140 - 0x108];
    Handle_14084B940 t140;                  // 0x140
};

// The owner's handle for the kind (0, 1, 2, 6 or 7), empty for any other kind.
// 0x000000014084B940
Handle_14084B940 sub_000000014084B940(const Owner_14084B940* pOwner, unsigned char nKind)
{
    switch (nKind)
    {
    case 0: return pOwner->t68;
    case 1: return pOwner->t140;
    case 2: return pOwner->tF8;
    case 6: return pOwner->tB0;
    case 7: return pOwner->t20;
    }
    return Handle_14084B940();
}
