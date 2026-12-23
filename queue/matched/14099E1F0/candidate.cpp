extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_14099E1F0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_14099E1F0;
struct Owner_99CB80
{
    void sub_000000014099CB80(void*context);   // 0x000000014099CB80
};
struct Object_88BA30;
Object_88BA30*sub_000000014088BA30(Object_88BA30*p,unsigned int flags);   // 0x000000014088BA30

struct Source_14099E1F0
{
    char unk0x00[0x348];
    char tData[8];                          // 0x348
};

struct Obj_14099E1F0
{
    void* unk0x00;
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* unk0x18;
    Handle_14099E1F0* pHandle;              // 0x20
    void* pObject;                          // 0x28
    RefCount_14099E1F0* pRep;               // 0x30
};

// 0x000000014099E1F0
void sub_000000014099E1F0(Obj_14099E1F0* pThis, Source_14099E1F0* pSource)
{
    pThis->p08 = 0;
    pThis->p10 = 0;
    if (pThis->pHandle)
    {
        ((Owner_99CB80*)(pThis->pHandle))->sub_000000014099CB80(pSource->tData);
        Handle_14099E1F0* pHandle = pThis->pHandle;
        pThis->pHandle = 0;
        if (pHandle)
            sub_000000014088BA30((Object_88BA30*)pHandle, 1);
    }
    RefCount_14099E1F0* pRep = pThis->pRep;
    pThis->pObject = 0;
    pThis->pRep = 0;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
