#include <intrin.h>

struct RefCount_14092DE30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Shared_14092DE30
{
    void* p;                                // 0x00
    RefCount_14092DE30* pRep;               // 0x08

    __forceinline void Reset()
    {
        RefCount_14092DE30* const pOld = pRep;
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

void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70
struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};
struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

struct Context_14092DE30
{
    char pad0000[0x348];
    char aReleased[0x1070];                 // 0x348
    char aRegistry[8];                      // 0x13B8
};

struct Object_14092DE30
{
    char pad000[0x18];
    char aTargets[6][0xB0];                 // 0x018
    Shared_14092DE30 aShared[4];            // 0x438
    sub_00000001409198E0Strc* apBuffers[4]; // 0x478
    void* apPayloads[10];                   // 0x498
    void* p4E8;                             // 0x4E8
    void* p4F0;                             // 0x4F0
    void* p4F8;                             // 0x4F8
    char pad500[0x28];
    void* p528;                             // 0x528
};

inline void Release_14092DE30(sub_00000001409198E0Strc*& pBuffer)
{
    if (pBuffer)
        sub_00000001409198E0(pBuffer);
    pBuffer = nullptr;
}

// Lets go of everything the object holds: its six targets, ten registered payloads, four buffers and four shared references.
// 0x000000014092DE30
void sub_000000014092DE30(Object_14092DE30* pThis, Context_14092DE30* pContext)
{
    if (pThis->p528)
        sub_00000001407DBB70(pThis->p528);
    pThis->p528 = nullptr;
    for (int i = 0; static_cast<unsigned int>(i) < 6; ++i)
        reinterpret_cast<Target_14090D9E0*>(pThis->aTargets[i])->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pContext->aReleased));
    for (int i = 0; i < 10; ++i)
        sub_00000001409A3300(reinterpret_cast<Registry_1409A3300*>(pContext->aRegistry), 11, pThis->apPayloads[i]);
    Release_14092DE30(pThis->apBuffers[0]);
    Release_14092DE30(pThis->apBuffers[1]);
    Release_14092DE30(pThis->apBuffers[2]);
    Release_14092DE30(pThis->apBuffers[3]);
    pThis->aShared[0].Reset();
    pThis->aShared[1].Reset();
    pThis->aShared[2].Reset();
    pThis->aShared[3].Reset();
    pThis->p4E8 = nullptr;
    pThis->p4F0 = nullptr;
    pThis->p4F8 = nullptr;
}
