// Creates a reference-counted 0xB8-byte object for this owner and pTarget and returns a reference to it (null when
// either is missing or the allocation fails).
#include <intrin.h>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70

struct Unk140950E60Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk140950E60Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141D38130;   // 0x0000000141D38130

struct Unk140950E60
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    Unk140950E60Quat tRotation;             // 0x2C

    Unk140950E60();
};

// Defined here (static, not inlined) so the compiler knows it leaves rdx and r8 alone, as LTCG did.
// 0x0000000140950E60
static __declspec(noinline) Unk140950E60* sub_0000000140950E60(Unk140950E60* pThis)
{
    pThis->p20 = nullptr;
    pThis->n28 = 0;
    pThis->p00 = nullptr;
    pThis->p08 = nullptr;
    pThis->p10 = nullptr;
    pThis->p18 = nullptr;
    pThis->tRotation = g_0000000141D38130;
    return pThis;
}

extern const char g_00000001417AFC30[];   // 0x00000001417AFC30
extern int g_0000000141F64F2C;            // 0x0000000141F64F2C

struct Object_140F04560
{
    const void* pVtbl;                      // 0x00
    volatile long nRefs;                    // 0x08
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    int n38;                                // 0x38
    void* pOwner;                           // 0x40
    Unk140950E60 tTransform;                // 0x48
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    void* pTarget;                          // 0x90
    void* p98;                              // 0x98
    int nA0;                                // 0xA0
    float fA4;                              // 0xA4
    float fA8;                              // 0xA8
    int nAC;                                // 0xAC
    int nB0;                                // 0xB0
    bool bB4;                               // 0xB4
    bool bB5;                               // 0xB5
    bool bB6;                               // 0xB6
};

struct Ref_140F04560
{
    Object_140F04560* p;

    Ref_140F04560() : p(nullptr) {}
    Ref_140F04560(Object_140F04560* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};

struct Owner_140F04560
{
    Ref_140F04560 Create(void* pTarget);
};

// 0x0000000140F04560
Ref_140F04560 Owner_140F04560::Create(void* pTarget)
{
    if (!this || !pTarget)
        return Ref_140F04560();
    Object_140F04560* pObject;
    if (g_0000000141DE7268)
        pObject = (Object_140F04560*)g_0000000141DE7268(sizeof(Object_140F04560), 8, 0);
    else
        pObject = (Object_140F04560*)sub_00000001407E2F70(sizeof(Object_140F04560), 8, 0);
    if (pObject)
    {
        pObject->nRefs = 0;
        pObject->n0C = 0;
        pObject->pVtbl = g_00000001417AFC30;
        pObject->p10 = nullptr;
        pObject->p18 = nullptr;
        pObject->n20 = 0;
        pObject->n24 = 0;
        pObject->p28 = nullptr;
        pObject->p30 = nullptr;
        pObject->n38 = -1;
        pObject->pOwner = this;
        sub_0000000140950E60(&pObject->tTransform);
        pObject->n88 = 0;
        pObject->nA0 = g_0000000141F64F2C;
        pObject->n8C = 0;
        pObject->pTarget = nullptr;
        pObject->p98 = nullptr;
        pObject->fA4 = 1.0f;
        pObject->fA8 = 0.0f;
        pObject->nAC = 0;
        pObject->nB0 = 0;
        pObject->bB4 = true;
        pObject->bB5 = true;
        pObject->bB6 = false;
        Ref_140F04560 tRef(pObject);
        tRef.p->pTarget = pTarget;
        return tRef;
    }
    return Ref_140F04560(pObject);
}
