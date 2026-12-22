// Gives a renderer pass's resources back: three shared objects are dropped, three handle lists are released against
// the source's data, and every pooled resource goes to the source's deferred-release registry.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_1409A2AC0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
struct DefaultAllocator { const void* pVtbl; };
extern const char g_0000000141788AB8[];     // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;            // 0x0000000141F2E780

inline IAllocator* GetAllocator_1409A2AC0()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}

struct Owner_99CB80 { void sub_000000014099CB80(void* context); };   // 0x000000014099CB80
struct Object_88BA30;
Object_88BA30* sub_000000014088BA30(Object_88BA30* p, unsigned int flags);   // 0x000000014088BA30
struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40
struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10

struct Shared_1409A2AC0
{
    void* pObject;                          // 0x00
    RefCount_1409A2AC0* pRep;               // 0x08

    void Release()
    {
        RefCount_1409A2AC0* pOld = pRep;
        pRep = nullptr;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                pOld->DeleteThis();
        }
    }
};
struct Handle_1409A2AC0
{
    Object_88BA30* p;

    void Reset()
    {
        Object_88BA30* pOld = p;
        p = nullptr;
        if (pOld)
            sub_000000014088BA30(pOld, 1);
    }
};
struct Group_1409A2AC0
{
    Object_00000001409A2FA0* p;

    void Reset()
    {
        Object_00000001409A2FA0* pOld = p;
        p = nullptr;
        if (pOld)
        {
            sub_0000000140855A40(pOld);
            GetAllocator_1409A2AC0()->Free(pOld);
        }
    }
};
struct Source_1409A2AC0
{
    char p000[0x348];
    char tData[0x1070];                     // 0x348
    char tRegistry[8];                      // 0x13B8

    void Release(int nId, void* pPayload) { sub_0000000140A15F10(reinterpret_cast<Registry_140A15F10*>(tRegistry), nId, pPayload); }
};
struct Pass_1409A2AC0
{
    char p00[0x20];
    Shared_1409A2AC0 aShared[3];            // 0x20
    char p50[0x10];
    void* pViewA;                           // 0x60
    void* pViewB;                           // 0x68
    void* pViewC;                           // 0x70
    void* pViewD;                           // 0x78
    void* pBufferA;                         // 0x80
    void* pBufferB;                         // 0x88
    void* aBuffers[3];                      // 0x90
    char pA8[8];
    Handle_1409A2AC0 aHandles[3];           // 0xB0
    Group_1409A2AC0 tGroup;                 // 0xC8

    void sub_00000001409A2AC0(Source_1409A2AC0* pSource);
};

// 0x00000001409A2AC0
void Pass_1409A2AC0::sub_00000001409A2AC0(Source_1409A2AC0* pSource)
{
    for (int i = 0; i < 3; ++i)
    {
        aShared[i].pObject = nullptr;
        aShared[i].Release();
        reinterpret_cast<Owner_99CB80*>(aHandles[i].p)->sub_000000014099CB80(pSource->tData);
        aHandles[i].Reset();
    }
    for (int i = 0; i < 3; ++i)
    {
        pSource->Release(11, aBuffers[i]);
        aBuffers[i] = nullptr;
    }
    tGroup.Reset();
    pSource->Release(11, pBufferA);
    pSource->Release(11, pBufferB);
    pSource->Release(21, pViewA);
    pSource->Release(21, pViewB);
    pSource->Release(21, pViewC);
    pSource->Release(21, pViewD);
}
