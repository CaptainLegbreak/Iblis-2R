struct Adapter_140B2F040
{
    void* pUnused;                                                                    // 0x00
    void (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, void* pThird, int nValue);                          // 0x08
    void* pContext;                                                                   // 0x10
};

Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
extern void* g_0000000141777478[];   // 0x0000000141777478

struct Owner_140B46930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(void* pData);
};

struct Handle_140B46930
{
    union
    {
        unsigned long long nOwner;
        unsigned char nTag;                 // low bit set: nothing to release
    };
    void* pData;
};

struct Object_140B46930
{
    void** pVtbl;                           // 0x00
    char pad08[0x38];
    Handle_140B46930 tSecond;               // 0x40
    char pad50[0x10];
    Handle_140B46930 tFirst;                // 0x60

    void Reset();
};

// Releases the two tagged handles, resets the vtable, then hands the object to the registry callback.
// 0x0000000140B46930
void Object_140B46930::Reset()
{
    if (!(tFirst.nTag & 1))
        reinterpret_cast<Owner_140B46930*>(tFirst.nOwner & ~1ULL)->Release(tFirst.pData);
    if (!(tSecond.nTag & 1))
        reinterpret_cast<Owner_140B46930*>(tSecond.nOwner & ~1ULL)->Release(tSecond.pData);
    pVtbl = reinterpret_cast<void**>((char*)g_0000000141777478);
    Adapter_140B2F040* pRegistry = sub_0000000140B2F040();
    pRegistry->pfnRegister(pRegistry->pContext, this, nullptr, nullptr, false, nullptr, 0);
}
