#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_0000000140657B40();   // 0x0000000140657B40

struct OptionalInt_140C8D790
{
    __declspec(align(4)) unsigned char aStorage[4];   // 0x00
    bool bHasValue;                             // 0x04

    OptionalInt_140C8D790(const OptionalInt_140C8D790& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (aStorage) int(*(const int*)tOther.aStorage);
    }
};

struct Limits_140C8D790
{
    OptionalInt_140C8D790 tMin;
    OptionalInt_140C8D790 tMax;
};
struct SliderSettings_140C8D790
{
    char pad00[0x34];
    Limits_140C8D790 tLimits;                   // 0x34
};

struct Widget
{
    virtual ~Widget();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0

struct SettingsSliderWidget_140C8D790 : Widget
{
    char pad08[0x5BC - 0x08];
    int nMin;                                   // 0x5BC
    int nMax;                                   // 0x5C0
    char pad5C4[0x1FC0 - 0x5C4];
    SliderSettings_140C8D790* pSettings;        // 0x1FC0
};

struct Binding_140C8D790
{
    virtual ~Binding_140C8D790();

    void* p08;                                  // 0x08
    SliderSettings_140C8D790* pSettings;        // 0x10
    const char* szWidget;                       // 0x18
};

struct UniquePtr_140C8D790
{
    Binding_140C8D790* p;

    UniquePtr_140C8D790(Binding_140C8D790* pNew) : p(pNew) {}
    UniquePtr_140C8D790(UniquePtr_140C8D790&& tOther) : p(tOther.Release()) {}
    Binding_140C8D790* Release()
    {
        Binding_140C8D790* pOld = p;
        p = nullptr;
        return pOld;
    }
    ~UniquePtr_140C8D790() { delete p; }
};

struct BindingArray_140C8D790
{
    UniquePtr_140C8D790* pData;                 // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    static void DestroyRange(UniquePtr_140C8D790* pFirst, UniquePtr_140C8D790* pLast)
    {
        for (; pFirst != pLast; ++pFirst)
            pFirst->~UniquePtr_140C8D790();
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired <= nCapacity)
            return;
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nRequired)
            nGrown = nRequired;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        UniquePtr_140C8D790* pNew = (UniquePtr_140C8D790*)pfnAllocate(pAllocator, nGrown * sizeof(UniquePtr_140C8D790), 16);
        UniquePtr_140C8D790* pDest = pNew;
        for (UniquePtr_140C8D790 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) UniquePtr_140C8D790(static_cast<UniquePtr_140C8D790&&>(*p));
        DestroyRange(pData, pData + nSize);
        if (!bNotOwned)
        {
            UniquePtr_140C8D790* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
};

struct Panel_140C8D790
{
    char pad00[0x180];
    BindingArray_140C8D790 tBindings;           // 0x188
};

template <class T>
inline T* WidgetCast(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
        if (pType == pWanted)
            return (T*)pWidget;
    return nullptr;
}

// Binds a settings entry to the slider widget it names, hands the slider its limits and keeps the binding.
// 0x0000000140C8D790
Binding_140C8D790* sub_0000000140C8D790(Panel_140C8D790* pPanel, Binding_140C8D790* pBinding)
{
    Widget* pWidget = UI_FindDescendantByName((Widget*)pPanel, pBinding->szWidget);
    if (pWidget)
    {
        SettingsSliderWidget_140C8D790* pSlider = WidgetCast<SettingsSliderWidget_140C8D790>(pWidget, sub_0000000140657B40());
        if (pSlider)
        {
            SliderSettings_140C8D790* pSettings = pBinding->pSettings;
            pSlider->pSettings = pSettings;
            if (pSettings)
            {
                Limits_140C8D790 tLimits = pSettings->tLimits;
                if (tLimits.tMin.bHasValue)
                    pSlider->nMin = *(int*)tLimits.tMin.aStorage;
                if (tLimits.tMax.bHasValue)
                    pSlider->nMax = *(int*)tLimits.tMax.aStorage;
            }
        }
    }
    BindingArray_140C8D790* pBindings = &pPanel->tBindings;
    if (pBindings->nSize == pBindings->nCapacity)
        pBindings->Reserve(pBindings->nCapacity + 1);
    UniquePtr_140C8D790* pSlot = pBindings->pData + pBindings->nSize;
    new (pSlot) UniquePtr_140C8D790(pBinding);
    ++pBindings->nSize;
    return pSlot->p;
}
