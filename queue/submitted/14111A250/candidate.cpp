struct PayloadInfo_14008F8C0;
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom); // 0x000000014008F8C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct PayloadSlot_14111A250 { unsigned long long nValue; char aStorage[32]; };
inline void ClearSlot_14111A250(PayloadSlot_14111A250* pSlot)
{
    IPayload_14008F8C0* pObject = ((Slot_14008F8C0*)pSlot)->Get();
    if (pObject) {
        pObject->Destroy(0);
        sub_000000014005F1C0((Tagged14005F1C0*)pSlot);
    }
}
// Swap three payloads through a local 40-byte inline storage slot.
// 0x000000014111A250
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther)
{
    PayloadSlot_14111A250 temp;
    temp.nValue = 1;
    sub_000000014008F8C0(&temp.nValue, &pThis->nValue);
    ClearSlot_14111A250(pThis);
    sub_000000014008F8C0(&pThis->nValue, &pOther->nValue);
    ClearSlot_14111A250(pOther);
    sub_000000014008F8C0(&pOther->nValue, &temp.nValue);
    ClearSlot_14111A250(&temp);
}


