#include <intrin.h>

struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0
struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300

struct RefCountBase_140935CB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct SharedPtr_140935CB0
{
    void* pObject;
    RefCountBase_140935CB0* pRep;

    void Reset()
    {
        RefCountBase_140935CB0* pOld = pRep;
        pObject = 0;
        pRep = 0;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

// A reference held on a 0x1409198E0 object.
struct Handle_140935CB0
{
    sub_00000001409198E0Strc* p;

    void Reset()
    {
        if (p)
            sub_00000001409198E0(p);
        p = 0;
    }
};

struct Object_140935CB0
{
    char aUnknown00[0x10];
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    SharedPtr_140935CB0 tShared30;      // 0x30
    SharedPtr_140935CB0 tShared40;      // 0x40
    Handle_140935CB0 tHandle50;         // 0x50
    Handle_140935CB0 tHandle58;         // 0x58
    void* p60;                          // 0x60
    void* p68;                          // 0x68
};

// Releases everything the object holds and unregisters its two handlers (id 11) from the owner's registry.
// 0x0000000140935CB0
void sub_0000000140935CB0(Object_140935CB0* pThis, char* pOwner)
{
    pThis->p10 = 0;
    pThis->p18 = 0;
    pThis->p20 = 0;
    pThis->p28 = 0;
    pThis->tShared30.Reset();
    pThis->tHandle50.Reset();
    pThis->tShared40.Reset();
    pThis->tHandle58.Reset();
    sub_00000001409A3300((Registry_1409A3300*)(pOwner + 0x13B8), 11, pThis->p60);
    sub_00000001409A3300((Registry_1409A3300*)(pOwner + 0x13B8), 11, pThis->p68);
}
