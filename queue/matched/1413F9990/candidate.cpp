// Ported by tools/clone_port.py from the verified 0x00000001413B4DE0 (sub_00000001413B4DE0): the same code once relocations are masked.
struct PayloadInfo_14008F8C0;
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses

struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250

// A callable: a function object of up to 40 bytes stored in place.
struct PayloadSlot_14111A250
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline explicit PayloadSlot_14111A250(void** pVtbl) { *(void***)this = pVtbl; }
    __forceinline ~PayloadSlot_14111A250() { Clear(); }
    __forceinline void Clear()
    {
        IPayload_14008F8C0* pObject = ((Slot_14008F8C0*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline void Assign(void** pVtbl)
    {
        PayloadSlot_14111A250 tNew(pVtbl);
        Clear();
        sub_000000014008F8C0(&nValue, &tNew.nValue);
    }
    __forceinline void SwapIn(void** pVtbl)
    {
        PayloadSlot_14111A250 tNew(pVtbl);
        sub_000000014111A250(&tNew, this);
    }
};

// The function objects' tables (each a captureless callback).
extern void* g_0000000141804688[];   // 0x0000000141804688
// the second callback's table: a different table the linker folded onto the same address
extern void* g_0000000141804688_Second[];   // 0x0000000141804688
extern void* g_000000014180A308[];   // 0x000000014180A308
extern void* g_0000000141804658[];   // 0x0000000141804658

struct Object_1413B4DE0
{
    char unk0x00[0x30];
    PayloadSlot_14111A250 tCallback30;      // 0x30
    PayloadSlot_14111A250 tCallback58;      // 0x58
    char unk0x80[0x50];
    PayloadSlot_14111A250 tCallbackD0;      // 0xD0
    PayloadSlot_14111A250 tCallbackF8;      // 0xF8
};

// Installs the object's four callbacks.
// 0x00000001413F9990
void sub_00000001413F9990(Object_1413B4DE0* pThis)
{
    pThis->tCallback30.Assign(g_0000000141804688);
    pThis->tCallback58.Assign(g_0000000141804688_Second);
    pThis->tCallbackD0.SwapIn(g_000000014180A308);
    pThis->tCallbackF8.SwapIn(g_0000000141804658);
}
