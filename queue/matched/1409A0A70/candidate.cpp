#include <intrin.h>

struct RefCount_1409A0A70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Shared_1409A0A70
{
    void* p;                                // 0x00
    RefCount_1409A0A70* pRep;               // 0x08

    __forceinline void Reset()
    {
        RefCount_1409A0A70* const pOld = pRep;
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

void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0
struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};
struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

struct Context_1409A0A70
{
    char pad0000[0x348];
    char aReleased[0x1070];                 // 0x348
    char aRegistry[8];                      // 0x13B8
};

struct Object_1409A0A70
{
    char pad000[0x18];
    char aTargets[6][0xB0];                 // 0x018
    Shared_1409A0A70 aShared[4];            // 0x438
    sub_000000014098C480Strc* apBuffers[4]; // 0x478
    void* apPayloads[10];                   // 0x498
    void* p4E8;                             // 0x4E8
    void* p4F0;                             // 0x4F0
    void* p4F8;                             // 0x4F8
    char pad500[0x28];
    void* p528;                             // 0x528
};

inline void Release_1409A0A70(sub_000000014098C480Strc*& pBuffer)
{
    if (pBuffer)
        sub_000000014098C480(pBuffer);
    pBuffer = nullptr;
}

// Lets go of everything the object holds: its six targets, ten registered payloads, four buffers and four shared references.
// 0x00000001409A0A70
void sub_00000001409A0A70(Object_1409A0A70* pThis, Context_1409A0A70* pContext)
{
    if (pThis->p528)
        sub_000000014084CCB0(pThis->p528);
    pThis->p528 = nullptr;
    for (int i = 0; static_cast<unsigned int>(i) < 6; ++i)
        reinterpret_cast<Target_140980580*>(pThis->aTargets[i])->sub_0000000140980580(reinterpret_cast<Owner_1409809B0*>(pContext->aReleased));
    for (int i = 0; i < 10; ++i)
        sub_0000000140A15F10(reinterpret_cast<Registry_140A15F10*>(pContext->aRegistry), 11, pThis->apPayloads[i]);
    Release_1409A0A70(pThis->apBuffers[0]);
    Release_1409A0A70(pThis->apBuffers[1]);
    Release_1409A0A70(pThis->apBuffers[2]);
    Release_1409A0A70(pThis->apBuffers[3]);
    pThis->aShared[0].Reset();
    pThis->aShared[1].Reset();
    pThis->aShared[2].Reset();
    pThis->aShared[3].Reset();
    pThis->p4E8 = nullptr;
    pThis->p4F0 = nullptr;
    pThis->p4F8 = nullptr;
}
