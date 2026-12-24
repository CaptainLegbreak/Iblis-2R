// iblis: std:c++17
// Move-constructs a record of a vtable and a small-buffer payload slot: the payload is moved into this slot
// (in place when it fits and can move, otherwise by taking over the other's heap block).
typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct PayloadInfo_14007FF80
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;
    char aStorage[0x20];

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }

    void MoveFrom(Slot_14007FF80* pOther)
    {
        nValue = 1;
        IPayload_14007FF80* pObject = pOther->Get();
        if (pObject)
        {
            PayloadInfo_14007FF80 tInfo;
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
                        pWhere = sub_0000000140B3AC60()->Allocate(nSize, 16);
                    if (pWhere != this)
                        nValue = (unsigned long long)pWhere | 1;
                    pObject->MoveTo(pWhere);
                    IPayload_14007FF80* pOld = pOther->Get();
                    if (pOld)
                    {
                        pOld->Destroy(0);
                        sub_000000014005EF70((Tagged14005F1C0*)pOther);
                    }
                    return;
                }
            }
            nValue = (unsigned long long)pOther->Get() | 1;
            pOther->nValue = 1;
        }
    }
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_00000001416EFAE0[];   // 0x00000001416EFAE0

struct Record_141185AC0
{
    const void* pVtbl;                      // 0x00
    Slot_14007FF80 tPayload;                // 0x08

    Record_141185AC0(Slot_14007FF80&& other);
};

// 0x0000000141185AC0
Record_141185AC0::Record_141185AC0(Slot_14007FF80&& other)
{
    pVtbl = g_000000014162B7F8;
    tPayload.MoveFrom(&other);
    pVtbl = ((void**)g_00000001416EFAE0);
}
