struct PayloadInfo_14007FF80;
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged); // 0x000000014005EF70
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom); // 0x000000014007FF80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct PayloadSlot_141095C00 { unsigned long long nValue; char aStorage[32]; };
inline void ClearSlot_141095C00(PayloadSlot_141095C00* pSlot)
{
    IPayload_14007FF80* pObject = ((Slot_14007FF80*)pSlot)->Get();
    if (pObject) {
        pObject->Destroy(0);
        sub_000000014005EF70((Tagged14005F1C0*)pSlot);
    }
}
// Swap three payloads through a local 40-byte inline storage slot.
// 0x0000000141095C00
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther)
{
    PayloadSlot_141095C00 temp;
    temp.nValue = 1;
    sub_000000014007FF80(&temp.nValue, &pThis->nValue);
    ClearSlot_141095C00(pThis);
    sub_000000014007FF80(&pThis->nValue, &pOther->nValue);
    ClearSlot_141095C00(pOther);
    sub_000000014007FF80(&pOther->nValue, &temp.nValue);
    ClearSlot_141095C00(&temp);
}


