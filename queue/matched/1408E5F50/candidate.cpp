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
struct Object_14091BF80;
void sub_000000014091BF80(Object_14091BF80* pThis, Context_14091BF80* pContext);   // 0x000000014091BF80
struct Obj_14092B5B0;
struct Source_14092B5B0;
void sub_000000014092B5B0(Obj_14092B5B0* pThis, Source_14092B5B0* pSource);   // 0x000000014092B5B0
struct Object_140935CB0;
void sub_0000000140935CB0(Object_140935CB0* pThis, char* pOwner);   // 0x0000000140935CB0

struct Range { void* pFirst; void* pLast; void* pEnd; void Clear() { pLast = nullptr; pFirst = nullptr; pEnd = nullptr; } };
struct Session_1408E5F50
{
    Context_14091BF80* pContext;            // 0x000
    char pad008[0x5E0];
    char aState[0x3F0];                     // 0x5E8
    struct Triple { void* p0; void* p8; void* p10; void Clear() { p0 = nullptr; p8 = nullptr; p10 = nullptr; } } tTriple; // 0x9D8
    char pad9F0[8];
    Range tRange2;                          // 0x9F8
    char padA10[0x30];
    Range tRange;                           // 0xA40
    char padA58[0x28];
    char aObject[0x4E0];                    // 0xA80
    Shared_14091BF80 tShared;               // 0xF60
    struct Buffer { sub_00000001409198E0Strc* p; void Reset() { if (p) sub_00000001409198E0(p); p = nullptr; } } tBuffer; // 0xF70
    void* pPayload;                         // 0xF78
    char padF80[0x18];
    char aTail[0x88];                       // 0xF98
    void* p1020;                            // 0x1020
    void* p1028;                            // 0x1028
};

// Lets go of the session's object, shared reference, buffer and two sub-states, and clears its slots.
// 0x00000001408E5F50
void sub_00000001408E5F50(Session_1408E5F50* pThis)
{
    pThis->tRange.Clear();
    sub_000000014091BF80(reinterpret_cast<Object_14091BF80*>(pThis->aObject), pThis->pContext);
    Context_14091BF80* pContext = pThis->pContext;
    pThis->tShared.Reset();
    sub_00000001409A3300(reinterpret_cast<Registry_1409A3300*>(pContext->aRegistry), 11, pThis->pPayload);
    pThis->tBuffer.Reset();
    pThis->tRange2.Clear();
    pThis->tTriple.Clear();
    sub_000000014092B5B0(reinterpret_cast<Obj_14092B5B0*>(pThis->aState), reinterpret_cast<Source_14092B5B0*>(pThis->pContext));
    sub_0000000140935CB0(reinterpret_cast<Object_140935CB0*>(pThis->aTail), reinterpret_cast<char*>(pThis->pContext));
    pThis->p1020 = nullptr;
    pThis->p1028 = nullptr;
}
