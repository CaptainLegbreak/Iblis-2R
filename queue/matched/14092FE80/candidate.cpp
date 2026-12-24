// Gives a renderer pass's resources back: three shared objects are dropped, three handle lists are released against
// the source's data, and every pooled resource goes to the source's deferred-release registry.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_14092FE80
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
extern const char g_000000014169B820[];     // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator;            // 0x0000000141E3F510

inline IAllocator* GetAllocator_14092FE80()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}

struct Owner_99CB80 { void sub_0000000140929F40(void* context); };   // 0x0000000140929F40
struct Object_88BA30;
Object_88BA30* sub_000000014081A630(Object_88BA30* p, unsigned int flags);   // 0x000000014081A630
struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890
struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300

struct Shared_14092FE80
{
    void* pObject;                          // 0x00
    RefCount_14092FE80* pRep;               // 0x08

    void Release()
    {
        RefCount_14092FE80* pOld = pRep;
        pRep = nullptr;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                pOld->DeleteThis();
        }
    }
};
struct Handle_14092FE80
{
    Object_88BA30* p;

    void Reset()
    {
        Object_88BA30* pOld = p;
        p = nullptr;
        if (pOld)
            sub_000000014081A630(pOld, 1);
    }
};
struct Group_14092FE80
{
    Object_0000000140930360* p;

    void Reset()
    {
        Object_0000000140930360* pOld = p;
        p = nullptr;
        if (pOld)
        {
            sub_00000001407E4890(pOld);
            GetAllocator_14092FE80()->Free(pOld);
        }
    }
};
struct Source_14092FE80
{
    char p000[0x348];
    char tData[0x1070];                     // 0x348
    char tRegistry[8];                      // 0x13B8

    void Release(int nId, void* pPayload) { sub_00000001409A3300(reinterpret_cast<Registry_1409A3300*>(tRegistry), nId, pPayload); }
};
struct Pass_14092FE80
{
    char p00[0x20];
    Shared_14092FE80 aShared[3];            // 0x20
    char p50[0x10];
    void* pViewA;                           // 0x60
    void* pViewB;                           // 0x68
    void* pViewC;                           // 0x70
    void* pViewD;                           // 0x78
    void* pBufferA;                         // 0x80
    void* pBufferB;                         // 0x88
    void* aBuffers[3];                      // 0x90
    char pA8[8];
    Handle_14092FE80 aHandles[3];           // 0xB0
    Group_14092FE80 tGroup;                 // 0xC8

    void sub_000000014092FE80(Source_14092FE80* pSource);
};

// 0x000000014092FE80
void Pass_14092FE80::sub_000000014092FE80(Source_14092FE80* pSource)
{
    for (int i = 0; i < 3; ++i)
    {
        aShared[i].pObject = nullptr;
        aShared[i].Release();
        reinterpret_cast<Owner_99CB80*>(aHandles[i].p)->sub_0000000140929F40(pSource->tData);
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
