// iblis: std:c++17
typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PayloadInfo_14008F8C0
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_140657D10
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

inline void* AllocPayload_140657D10(size_t nSize)
{
    return sub_0000000140BB4BD0()->Allocate(nSize, 16);
}

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_140657D10
{
    unsigned long long nValue;
    char aRest[0x20];

    IPayload_140657D10* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_140657D10*)(nValue & ~1ull) : (IPayload_140657D10*)this;
    }

    void Reset()
    {
        IPayload_140657D10* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Owner_140657D10
{
    char _unk0x000[0x1A0];
    Slot_140657D10 tSlot;           // 0x1A0
};

// Replaces the owner's payload with a copy of pFrom's, then empties pFrom.
// 0x0000000140657D10
void sub_0000000140657D10(Owner_140657D10* pThis, Slot_140657D10* pFrom)
{
    Slot_140657D10* pTo = &pThis->tSlot;
    if (pFrom != pTo)
    {
        pTo->Reset();
        IPayload_140657D10* pObject = pFrom->Get();
        if (pObject)
        {
            PayloadInfo_14008F8C0 tInfo;
            pObject->GetInfo(&tInfo);
            const size_t& nSize = tInfo.nSize;
            const size_t& nAlign = tInfo.nAlign;
            void* pWhere;
            if (tInfo.bInline && nSize <= 0x28 && nAlign <= 8)
                pWhere = pTo;
            else
                pWhere = AllocPayload_140657D10(nSize);
            if (pWhere != pTo)
                pTo->nValue = (unsigned long long)pWhere | 1;
            pObject->CopyTo(pWhere);
        }
    }
    pFrom->Reset();
}
