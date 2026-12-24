#include <intrin.h>

struct RefCount_14091BF80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Shared_14091BF80
{
    void* p;                                // 0x00
    RefCount_14091BF80* pRep;               // 0x08

    __forceinline void Reset()
    {
        RefCount_14091BF80* const pOld = pRep;
        p = nullptr;
        pRep = nullptr;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            nWeaks -= 1;
            if (!nWeaks)
                pOld->DeleteThis();

        }
    }
};

struct Array_14092A140;
void sub_000000014092A140(Array_14092A140* pArray, void* pList);   // 0x000000014092A140
struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};
struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

struct Context_14091BF80
{
    char pad0000[0x348];
    char aReleased[0x1070];                 // 0x348
    char aRegistry[8];                      // 0x13B8
};

struct Object_14091BF80
{
    void* p00;                              // 0x000
    Shared_14091BF80 aShared[3];            // 0x008
    char aList[0x398];                      // 0x038
    sub_00000001409198E0Strc* pBuffer;      // 0x3D0
    void* p3D8;                             // 0x3D8
    char pad3E0[0x10];
    void* p3F0;                             // 0x3F0
    char pad3F8[0x20];
    char aTarget[8];                        // 0x418
};

// Lets go of everything the object holds: its list, its target, three shared references, and two buffers.
// 0x000000014091BF80
void sub_000000014091BF80(Object_14091BF80* pThis, Context_14091BF80* pContext)
{
    sub_000000014092A140(reinterpret_cast<Array_14092A140*>(pThis->aList), pContext->aReleased);
    if (pThis->p3F0)
        reinterpret_cast<Target_14090D9E0*>(pThis->aTarget)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pContext->aReleased));
    pThis->aShared[0].Reset();
    pThis->aShared[1].Reset();
    pThis->aShared[2].Reset();
    sub_00000001409A3300(reinterpret_cast<Registry_1409A3300*>(pContext->aRegistry), 11, pThis->p3D8);
    if (pThis->pBuffer)
        sub_00000001409198E0(pThis->pBuffer);
    pThis->pBuffer = nullptr;
}
