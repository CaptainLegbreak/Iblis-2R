extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_140991170
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Owner_99CB80 { void sub_000000014099CB80(void* context); };   // 0x000000014099CB80
struct Object_88BA30;
Object_88BA30* sub_000000014088BA30(Object_88BA30* p, unsigned int flags);   // 0x000000014088BA30

struct Handle_140991170 { char aData[0x88]; };

struct HandleArray_140991170
{
    Handle_140991170* pData;                // 0x00
    unsigned long long nSize;               // 0x08

    Handle_140991170* begin() { return pData; }
    Handle_140991170* end() { return pData + nSize; }
    void Clear()
    {
        for (Handle_140991170& tHandle : *this)
            sub_000000014088BA30(reinterpret_cast<Object_88BA30*>(&tHandle), 0);
        nSize = 0;
    }
};

struct Source_140991170
{
    char unk0x00[0x348];
    char tData[8];                          // 0x348
};

struct Obj_140991170
{
    char unk0x00[0x40];
    void* pObject;                          // 0x40
    RefCount_140991170* pRep;               // 0x48
    char unk0x50[0x458];
    HandleArray_140991170 handles;          // 0x4A8
};

// Releases every handle against the source's data, destroys them in place, empties the list and drops the shared object.
// 0x0000000140991170
void sub_0000000140991170(Obj_140991170* pThis, Source_140991170* pSource)
{
    for (Handle_140991170& tHandle : pThis->handles)
        reinterpret_cast<Owner_99CB80*>(&tHandle)->sub_000000014099CB80(pSource->tData);
    pThis->handles.Clear();
    RefCount_140991170* pRep = pThis->pRep;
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
