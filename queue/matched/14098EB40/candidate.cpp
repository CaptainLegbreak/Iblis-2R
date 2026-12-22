#include <intrin.h>

struct RefCount_14098EB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Shared_14098EB40
{
    void* p;                                // 0x00
    RefCount_14098EB40* pRep;               // 0x08

    __forceinline void Reset()
    {
        RefCount_14098EB40* const pOld = pRep;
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

struct Array_14099CD80;
void sub_000000014099CD80(Array_14099CD80* pArray, void* pList);   // 0x000000014099CD80
struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};
struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

struct Context_14098EB40
{
    char pad0000[0x348];
    char aReleased[0x1070];                 // 0x348
    char aRegistry[8];                      // 0x13B8
};

struct Object_14098EB40
{
    void* p00;                              // 0x000
    Shared_14098EB40 aShared[3];            // 0x008
    char aList[0x398];                      // 0x038
    sub_000000014098C480Strc* pBuffer;      // 0x3D0
    void* p3D8;                             // 0x3D8
    char pad3E0[0x10];
    void* p3F0;                             // 0x3F0
    char pad3F8[0x20];
    char aTarget[8];                        // 0x418
};

// Lets go of everything the object holds: its list, its target, three shared references, and two buffers.
// 0x000000014098EB40
void sub_000000014098EB40(Object_14098EB40* pThis, Context_14098EB40* pContext)
{
    sub_000000014099CD80(reinterpret_cast<Array_14099CD80*>(pThis->aList), pContext->aReleased);
    if (pThis->p3F0)
        reinterpret_cast<Target_140980580*>(pThis->aTarget)->sub_0000000140980580(reinterpret_cast<Owner_1409809B0*>(pContext->aReleased));
    pThis->aShared[0].Reset();
    pThis->aShared[1].Reset();
    pThis->aShared[2].Reset();
    sub_0000000140A15F10(reinterpret_cast<Registry_140A15F10*>(pContext->aRegistry), 11, pThis->p3D8);
    if (pThis->pBuffer)
        sub_000000014098C480(pThis->pBuffer);
    pThis->pBuffer = nullptr;
}
