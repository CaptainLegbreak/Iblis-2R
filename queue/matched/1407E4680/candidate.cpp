extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14016E960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_1407E4680
{
    void* pObject;                          // 0x00
    RefCount_14016E960* pRef;               // 0x08
};

struct Settings_1407E4680 { char aData[0xB0]; };
struct Array_1407E4680 { char aData[0x18]; };

struct Object_0000000140930360;
struct Array_140819960;
struct Array_14081A1F0;
struct Object_14081A170;
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890
void sub_0000000140819960(Array_140819960* pArray);   // 0x0000000140819960
void sub_000000014081A170(void* pUnused, Object_14081A170* pObject);   // 0x000000014081A170
void sub_000000014081A1F0(Array_14081A1F0* pArray);   // 0x000000014081A1F0

extern const void* const g_000000014166CA90[];   // 0x000000014166CA90

struct Members_1407E4680
{
    SharedPtr_1407E4680 t10;                // 0x010
    SharedPtr_1407E4680 t20;                // 0x020
    SharedPtr_1407E4680 t30;                // 0x030
    SharedPtr_1407E4680 t40;                // 0x040
    char unk0x50[0x30];
    Array_1407E4680 tArray80;               // 0x080
    Settings_1407E4680 tSettings98;         // 0x098
    Settings_1407E4680 tSettings148;        // 0x148
    Array_1407E4680 tArray1F8;              // 0x1F8
    char unk0x210[0x298];
    Array_1407E4680 tArray4A8;              // 0x4A8
    Object_14081A170* pOwned;               // 0x4C0
};

struct Object_1407E4680
{
    const void* pVtbl;                      // 0x000
    char unk0x08[8];
    Members_1407E4680 tMembers;             // 0x010
};

static inline void Release(RefCount_14016E960* pRef)
{
    if (pRef && _InterlockedDecrement(&pRef->nUses) == 0)
    {
        pRef->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRef->DeleteThis();
    }
}

// The destructor: drops the owned object, the arrays, the two settings blocks and the four shared pointers.
// non-original: the member destructors are written out as calls, last member first; the first argument of
// 0x000000014081A170 (the deleter) is ignored by the callee, so the object stands in for it.
// 0x00000001407E4680
void sub_00000001407E4680(Object_1407E4680* pObject)
{
    pObject->pVtbl = g_000000014166CA90;
    Members_1407E4680& t = pObject->tMembers;
    if (t.pOwned)
        sub_000000014081A170(pObject, t.pOwned);
    sub_000000014081A1F0(reinterpret_cast<Array_14081A1F0*>(&t.tArray4A8));
    sub_0000000140819960(reinterpret_cast<Array_140819960*>(&t.tArray1F8));
    sub_00000001407E4890(reinterpret_cast<Object_0000000140930360*>(&t.tSettings148));
    sub_00000001407E4890(reinterpret_cast<Object_0000000140930360*>(&t.tSettings98));
    sub_0000000140819960(reinterpret_cast<Array_140819960*>(&t.tArray80));
    Release(t.t40.pRef);
    Release(t.t30.pRef);
    Release(t.t20.pRef);
    Release(t.t10.pRef);
}
