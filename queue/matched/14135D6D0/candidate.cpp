struct PayloadInfo_14007FF80;
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses

struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00

// A callable: a function object of up to 40 bytes stored in place.
struct PayloadSlot_141095C00
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline explicit PayloadSlot_141095C00(void** pVtbl) { *(void***)this = pVtbl; }
    __forceinline ~PayloadSlot_141095C00() { Clear(); }
    __forceinline void Clear()
    {
        IPayload_14007FF80* pObject = ((Slot_14007FF80*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline void Assign(void** pVtbl)
    {
        PayloadSlot_141095C00 tNew(pVtbl);
        Clear();
        sub_000000014007FF80(&nValue, &tNew.nValue);
    }
    __forceinline void SwapIn(void** pVtbl)
    {
        PayloadSlot_141095C00 tNew(pVtbl);
        sub_0000000141095C00(&tNew, this);
    }
};

// The function objects' tables (each a captureless callback).
extern void* g_000000014171C3D8[];   // 0x000000014171C3D8
extern void* g_000000014171C288[];   // 0x000000014171C288
extern void* g_000000014171BE08[];   // 0x000000014171BE08
extern void* g_000000014171C3A8[];   // 0x000000014171C3A8

struct Object_141326A60
{
    char unk0x00[0x30];
    PayloadSlot_141095C00 tCallback30;      // 0x30
    PayloadSlot_141095C00 tCallback58;      // 0x58
    char unk0x80[0x50];
    PayloadSlot_141095C00 tCallbackD0;      // 0xD0
    PayloadSlot_141095C00 tCallbackF8;      // 0xF8
};

// Installs the object's four callbacks.
// 0x000000014135D6D0
void sub_000000014135D6D0(Object_141326A60* pThis)
{
    pThis->tCallback30.Assign(g_000000014171C3D8);
    pThis->tCallback58.Assign(g_000000014171C288);
    pThis->tCallbackD0.SwapIn(g_000000014171BE08);
    pThis->tCallbackF8.SwapIn(g_000000014171C3A8);
}
