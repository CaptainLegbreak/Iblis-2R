// 0x00000001408FDE80  finishes the slot a handle copy names: two owner steps around the slot's own virtual call,
// marks the slot's bit in the owner's mask; the copy's destructor hands the owner on; always returns true

extern "C" long _InterlockedOr(long volatile* pValue, long nMask);
#pragma intrinsic(_InterlockedOr)

struct sub_00000001408FDE80_Owner;

struct sub_00000001408FDE80_Slot
{
    virtual void Unknown00();
    virtual void Finish(void* pData);   // 0x08
};

struct sub_00000001408FDE80_Handle
{
    unsigned long long nIndex;                 // 0x00
    sub_00000001408FDE80_Owner* pOwner;        // 0x08

    ~sub_00000001408FDE80_Handle();
    sub_00000001408FDE80_Slot* GetSlot() const { return (sub_00000001408FDE80_Slot*)((char*)pOwner + nIndex * 0x188); }
};

struct sub_00000001408FDE80_Object
{
    void* pVtbl;                               // 0x00
    sub_00000001408FDE80_Handle tHandle;       // 0x08
};

void sub_00000001408FBE50(sub_00000001408FDE80_Owner* pOwner, sub_00000001408FDE80_Slot* pSlot, bool bFlag);   // 0x00000001408FBE50
// iblis: differs this unit's own view of the types; same registers and sizes
struct Manager_1408FBEF0
{
    void Unregister(sub_00000001408FDE80_Slot* pSlot);   // 0x00000001408FBEF0
};
void sub_00000001408FBC50(sub_00000001408FDE80_Owner* pOwner);   // 0x00000001408FBC50

inline sub_00000001408FDE80_Handle::~sub_00000001408FDE80_Handle()
{
    sub_00000001408FBC50(pOwner);
}

// 0x00000001408FDE80
bool sub_00000001408FDE80(sub_00000001408FDE80_Object* pObject)
{
    sub_00000001408FDE80_Handle tHandle = pObject->tHandle;
    return [&]() -> bool
    {
        sub_00000001408FDE80_Slot* pSlot = tHandle.GetSlot();
        sub_00000001408FBE50(tHandle.pOwner, pSlot, true);
        pSlot->Finish((char*)pSlot + 0x138);
        ((Manager_1408FBEF0*)(tHandle.pOwner))->Unregister(pSlot);
        _InterlockedOr((long volatile*)((char*)tHandle.pOwner + 0x3328), 1 << tHandle.nIndex);
        return true;
    }();
}
