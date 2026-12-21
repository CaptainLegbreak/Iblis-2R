typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PayloadInfo_140255C00
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_140255C00
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_140255C00* pInfo);
    virtual void Unknown18();
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

inline void* AllocPayload_140255C00(size_t nSize)
{
    return sub_0000000140BB4BD0()->Alloc(nSize, 16);
}

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_140255C00
{
    unsigned long long nValue;

    IPayload_140255C00* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_140255C00*)(nValue & ~1ull) : (IPayload_140255C00*)this;
    }

    void Clear()
    {
        IPayload_140255C00* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }

    void Reset()
    {
        IPayload_140255C00* pObject = Get();
        if (pObject)
            pObject->Destroy(0);
        sub_000000014005F1C0((Tagged14005F1C0*)this);
    }
};

struct Owner_140255C00
{
    char unk0x00[0xA8];
    Slot_140255C00 tSlot;                   // 0xA8
};

// Moves the payload in pFrom into the owner's slot (when there is an owner), then destroys what is left in pFrom.
// 0x0000000140255C00
void sub_0000000140255C00(Owner_140255C00* pOwner, Slot_140255C00* pFrom)
{
    if (!pOwner)
    {
        pFrom->Clear();
        return;
    }
    {
        Slot_140255C00* pTo = &pOwner->tSlot;
        if (pFrom != pTo)
        {
            pTo->Reset();
            IPayload_140255C00* pObject = pFrom->Get();
            if (pObject)
            {
                PayloadInfo_140255C00 tInfo;
                pObject->GetInfo(&tInfo);
                void* pWhere;
                if (tInfo.bInline && tInfo.nSize <= 0x28 && tInfo.nAlign <= 8)
                    pWhere = pTo;
                else
                    pWhere = AllocPayload_140255C00(tInfo.nSize);
                if (pWhere != pTo)
                    pTo->nValue = (unsigned long long)pWhere | 1;
                pObject->MoveTo(pWhere);
            }
        }
    }
    pFrom->Clear();
}
