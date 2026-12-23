// iblis: std:c++17
typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PayloadInfo_140C79D10
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_140C79D10
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_140C79D10* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_140C79D10
{
    unsigned long long nValue;
    char aStorage[0x20];

    IPayload_140C79D10* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_140C79D10*)(nValue & ~1ull) : (IPayload_140C79D10*)this;
    }

    __forceinline Slot_140C79D10(Slot_140C79D10&& tOther) { MoveFrom(&tOther); }
    __forceinline ~Slot_140C79D10()
    {
        IPayload_140C79D10* pOld = Get();
        if (pOld)
        {
            pOld->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }

    __forceinline void MoveFrom(Slot_140C79D10* pOther)
    {
        nValue = 1;
        IPayload_140C79D10* pObject = pOther->Get();
        if (pObject)
        {
            PayloadInfo_140C79D10 tInfo;
            pObject->GetInfo(&tInfo);
            if (tInfo.bInline)
            {
                size_t nSizeLocal = tInfo.nSize;
    size_t& nSize = nSizeLocal;
                size_t nAlign = tInfo.nAlign;
                if (nSize <= 0x28 && nAlign <= 8 || !(pOther->nValue & 1))
                {
                    void* pWhere;
                    if (nSize <= 0x28 && nAlign <= 8)
                        pWhere = this;
                    else
                        pWhere = sub_0000000140BB4BD0()->Allocate(nSize, 16);
                    if (pWhere != this)
                        nValue = (unsigned long long)pWhere | 1;
                    pObject->MoveTo(pWhere);
                    IPayload_140C79D10* pOld = pOther->Get();
                    if (pOld)
                    {
                        pOld->Destroy(0);
                        sub_000000014005F1C0((Tagged14005F1C0*)pOther);
                    }
                    return;
                }
            }
            nValue = (unsigned long long)pOther->Get() | 1;
            pOther->nValue = 1;
        }
    }
};

struct Service_140C79D10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Post(unsigned long long a, unsigned long long b, Slot_140C79D10 tCallback);   // vtable + 0x70
};
struct Owner_140C79D10
{
    void* p00;                              // 0x00
    Service_140C79D10* pService;            // 0x08
};

// Hands a callback on to the service, moved out of the caller's object.
// 0x0000000140C79D10
void sub_0000000140C79D10(Owner_140C79D10* pThis, unsigned long long a, unsigned long long b, Slot_140C79D10 tCallback)
{
    pThis->pService->Post(a, b, static_cast<Slot_140C79D10&&>(tCallback));
}
