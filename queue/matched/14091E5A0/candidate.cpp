extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_14091E5A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Owner_99CB80 { void sub_0000000140929F40(void* context); };   // 0x0000000140929F40
struct Object_88BA30;
Object_88BA30* sub_000000014081A630(Object_88BA30* p, unsigned int flags);   // 0x000000014081A630

struct Handle_14091E5A0 { char aData[0x88]; };

struct HandleArray_14091E5A0
{
    Handle_14091E5A0* pData;                // 0x00
    unsigned long long nSize;               // 0x08

    Handle_14091E5A0* begin() { return pData; }
    Handle_14091E5A0* end() { return pData + nSize; }
    void Clear()
    {
        for (Handle_14091E5A0& tHandle : *this)
            sub_000000014081A630(reinterpret_cast<Object_88BA30*>(&tHandle), 0);
        nSize = 0;
    }
};

struct Source_14091E5A0
{
    char unk0x00[0x348];
    char tData[8];                          // 0x348
};

struct Obj_14091E5A0
{
    char unk0x00[0x40];
    void* pObject;                          // 0x40
    RefCount_14091E5A0* pRep;               // 0x48
    char unk0x50[0x458];
    HandleArray_14091E5A0 handles;          // 0x4A8
};

// Releases every handle against the source's data, destroys them in place, empties the list and drops the shared object.
// 0x000000014091E5A0
void sub_000000014091E5A0(Obj_14091E5A0* pThis, Source_14091E5A0* pSource)
{
    for (Handle_14091E5A0& tHandle : pThis->handles)
        reinterpret_cast<Owner_99CB80*>(&tHandle)->sub_0000000140929F40(pSource->tData);
    pThis->handles.Clear();
    RefCount_14091E5A0* pRep = pThis->pRep;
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
