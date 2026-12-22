extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1401AC2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_140855830
{
    void* pObject;                          // 0x00
    RefCount_1401AC2B0* pRef;               // 0x08
};

struct Settings_140855830 { char aData[0xB0]; };
struct Array_140855830 { char aData[0x18]; };

struct Object_00000001409A2FA0;
struct Array_14088AD60;
struct Array_14088B5F0;
struct Object_14088B570;
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40
void sub_000000014088AD60(Array_14088AD60* pArray);   // 0x000000014088AD60
void sub_000000014088B570(void* pUnused, Object_14088B570* pObject);   // 0x000000014088B570
void sub_000000014088B5F0(Array_14088B5F0* pArray);   // 0x000000014088B5F0

extern const void* const g_0000000141759C18[];   // 0x0000000141759C18

struct Members_140855830
{
    SharedPtr_140855830 t10;                // 0x010
    SharedPtr_140855830 t20;                // 0x020
    SharedPtr_140855830 t30;                // 0x030
    SharedPtr_140855830 t40;                // 0x040
    char unk0x50[0x30];
    Array_140855830 tArray80;               // 0x080
    Settings_140855830 tSettings98;         // 0x098
    Settings_140855830 tSettings148;        // 0x148
    Array_140855830 tArray1F8;              // 0x1F8
    char unk0x210[0x298];
    Array_140855830 tArray4A8;              // 0x4A8
    Object_14088B570* pOwned;               // 0x4C0
};

struct Object_140855830
{
    const void* pVtbl;                      // 0x000
    char unk0x08[8];
    Members_140855830 tMembers;             // 0x010
};

static inline void Release(RefCount_1401AC2B0* pRef)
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
// 0x000000014088B570 (the deleter) is ignored by the callee, so the object stands in for it.
// 0x0000000140855830
void sub_0000000140855830(Object_140855830* pObject)
{
    pObject->pVtbl = g_0000000141759C18;
    Members_140855830& t = pObject->tMembers;
    if (t.pOwned)
        sub_000000014088B570(pObject, t.pOwned);
    sub_000000014088B5F0(reinterpret_cast<Array_14088B5F0*>(&t.tArray4A8));
    sub_000000014088AD60(reinterpret_cast<Array_14088AD60*>(&t.tArray1F8));
    sub_0000000140855A40(reinterpret_cast<Object_00000001409A2FA0*>(&t.tSettings148));
    sub_0000000140855A40(reinterpret_cast<Object_00000001409A2FA0*>(&t.tSettings98));
    sub_000000014088AD60(reinterpret_cast<Array_14088AD60*>(&t.tArray80));
    Release(t.t40.pRef);
    Release(t.t30.pRef);
    Release(t.t20.pRef);
    Release(t.t10.pRef);
}
