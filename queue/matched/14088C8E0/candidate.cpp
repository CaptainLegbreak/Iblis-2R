// 0x000000014088C8E0  finishes the slot a handle copy names: two owner steps around the slot's own virtual call,
// marks the slot's bit in the owner's mask; the copy's destructor hands the owner on; always returns true

extern "C" long _InterlockedOr(long volatile* pValue, long nMask);
#pragma intrinsic(_InterlockedOr)

struct sub_000000014088C8E0_Owner;

struct sub_000000014088C8E0_Slot
{
    virtual void Unknown00();
    virtual void Finish(void* pData);   // 0x08
};

struct sub_000000014088C8E0_Handle
{
    unsigned long long nIndex;                 // 0x00
    sub_000000014088C8E0_Owner* pOwner;        // 0x08

    ~sub_000000014088C8E0_Handle();
    sub_000000014088C8E0_Slot* GetSlot() const { return (sub_000000014088C8E0_Slot*)((char*)pOwner + nIndex * 0x188); }
};

struct sub_000000014088C8E0_Object
{
    void* pVtbl;                               // 0x00
    sub_000000014088C8E0_Handle tHandle;       // 0x08
};

void sub_000000014088AA60(sub_000000014088C8E0_Owner* pOwner, sub_000000014088C8E0_Slot* pSlot, bool bFlag);   // 0x000000014088AA60
// iblis: differs this unit's own view of the types; same registers and sizes
struct Manager_14088AB00
{
    void Unregister(sub_000000014088C8E0_Slot* pSlot);   // 0x000000014088AB00
};
void sub_000000014088A860(sub_000000014088C8E0_Owner* pOwner);   // 0x000000014088A860

inline sub_000000014088C8E0_Handle::~sub_000000014088C8E0_Handle()
{
    sub_000000014088A860(pOwner);
}

// 0x000000014088C8E0
bool sub_000000014088C8E0(sub_000000014088C8E0_Object* pObject)
{
    sub_000000014088C8E0_Handle tHandle = pObject->tHandle;
    return [&]() -> bool
    {
        sub_000000014088C8E0_Slot* pSlot = tHandle.GetSlot();
        sub_000000014088AA60(tHandle.pOwner, pSlot, true);
        pSlot->Finish((char*)pSlot + 0x138);
        ((Manager_14088AB00*)(tHandle.pOwner))->Unregister(pSlot);
        _InterlockedOr((long volatile*)((char*)tHandle.pOwner + 0x3328), 1 << tHandle.nIndex);
        return true;
    }();
}
