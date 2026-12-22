extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417B9478[];   // 0x00000001417B9478

// The owner the new object reports to: reference-counted, with a notification at slot 16.
struct Owner_140FBF680
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Notify(int nValue);
    volatile long nUses;                    // 0x08
};

// A reference-counted object tied to a source and an owner.
struct Base_140FBF680
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Base_140FBF680* pSelf;                  // 0x10
    void* pSource;                          // 0x18
    Owner_140FBF680* pOwner;                // 0x20

    __forceinline Base_140FBF680(void* pSourceIn, Owner_140FBF680* pOwnerIn)
    {
        nUses = 0;
        nWeaks = 0;
        pVtbl = g_00000001417BC638;
        pSelf = this;
        pSource = pSourceIn;
        pOwner = pOwnerIn;
        if (pOwnerIn)
            _InterlockedIncrement(&pOwnerIn->nUses);
    }
};

struct Object_140FBF680 : Base_140FBF680
{
    int nKind;                              // 0x28
    int nValue;                             // 0x2C
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48

    __forceinline Object_140FBF680(void* pSourceIn, Owner_140FBF680* pOwnerIn, int nKindIn, int nValueIn)
        : Base_140FBF680(pSourceIn, pOwnerIn)
    {
        nValue = nValueIn;
        nKind = nKindIn;
        pVtbl = g_00000001417B9478;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        if (pOwner)
            pOwner->Notify(nValue);
    }

    static void* operator new(unsigned long long nSize) noexcept
    {
        if (g_0000000141DE7268)
            return g_0000000141DE7268(nSize, 8, 0);
        return sub_00000001407E2F70(nSize, 8, 0);
    }
};

// A counted pointer.
struct Ref_140FBF680
{
    Object_140FBF680* pObject;
};

// Makes the object and returns a counted pointer to it (null if it could not be allocated).
// 0x0000000140FBF680
Ref_140FBF680* sub_0000000140FBF680(Ref_140FBF680* pResult, void* pSource, Owner_140FBF680* pOwner, int nKind, int nValue)
{
    Object_140FBF680* pObject = new Object_140FBF680(pSource, pOwner, nKind, nValue);
    if (pObject)
    {
        pResult->pObject = pObject;
        _InterlockedIncrement(&pObject->nUses);
    }
    else
    {
        pResult->pObject = nullptr;
    }
    return pResult;
}
