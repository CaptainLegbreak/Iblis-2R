#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_00000001406C74A0();   // 0x00000001406C74A0

struct OptionalInt_140D10150
{
    __declspec(align(4)) unsigned char aStorage[4];   // 0x00
    bool bHasValue;                             // 0x04

    OptionalInt_140D10150(const OptionalInt_140D10150& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (aStorage) int(*(const int*)tOther.aStorage);
    }
};

struct Limits_140D10150
{
    OptionalInt_140D10150 tMin;
    OptionalInt_140D10150 tMax;
};
struct SliderSettings_140D10150
{
    char pad00[0x34];
    Limits_140D10150 tLimits;                   // 0x34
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
    virtual EnumType_000000014014D5A0* GetType();
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600

struct SettingsSliderWidget_140D10150 : Widget
{
    char pad08[0x5BC - 0x08];
    int nMin;                                   // 0x5BC
    int nMax;                                   // 0x5C0
    char pad5C4[0x1FC0 - 0x5C4];
    SliderSettings_140D10150* pSettings;        // 0x1FC0
};

struct Binding_140D10150
{
    virtual ~Binding_140D10150();

    void* p08;                                  // 0x08
    SliderSettings_140D10150* pSettings;        // 0x10
    const char* szWidget;                       // 0x18
};

struct UniquePtr_140D10150
{
    Binding_140D10150* p;

    UniquePtr_140D10150(Binding_140D10150* pNew) : p(pNew) {}
    UniquePtr_140D10150(UniquePtr_140D10150&& tOther) : p(tOther.Release()) {}
    Binding_140D10150* Release()
    {
        Binding_140D10150* pOld = p;
        p = nullptr;
        return pOld;
    }
    ~UniquePtr_140D10150() { delete p; }
};

struct BindingArray_140D10150
{
    UniquePtr_140D10150* pData;                 // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    static void DestroyRange(UniquePtr_140D10150* pFirst, UniquePtr_140D10150* pLast)
    {
        for (; pFirst != pLast; ++pFirst)
            pFirst->~UniquePtr_140D10150();
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired <= nCapacity)
            return;
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nRequired)
            nGrown = nRequired;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        UniquePtr_140D10150* pNew = (UniquePtr_140D10150*)pfnAllocate(pAllocator, nGrown * sizeof(UniquePtr_140D10150), 16);
        UniquePtr_140D10150* pDest = pNew;
        for (UniquePtr_140D10150 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) UniquePtr_140D10150(static_cast<UniquePtr_140D10150&&>(*p));
        DestroyRange(pData, pData + nSize);
        if (!bNotOwned)
        {
            UniquePtr_140D10150* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
};

struct Panel_140D10150
{
    char pad00[0x188];
    BindingArray_140D10150 tBindings;           // 0x188
};

template <class T>
inline T* WidgetCast(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
        if (pType == pWanted)
            return (T*)pWidget;
    return nullptr;
}

// Binds a settings entry to the slider widget it names, hands the slider its limits and keeps the binding.
// 0x0000000140D10150
Binding_140D10150* sub_0000000140D10150(Panel_140D10150* pPanel, Binding_140D10150* pBinding)
{
    Widget* pWidget = UI_FindDescendantByName((Widget*)pPanel, pBinding->szWidget);
    if (pWidget)
    {
        SettingsSliderWidget_140D10150* pSlider = WidgetCast<SettingsSliderWidget_140D10150>(pWidget, sub_00000001406C74A0());
        if (pSlider)
        {
            SliderSettings_140D10150* pSettings = pBinding->pSettings;
            pSlider->pSettings = pSettings;
            if (pSettings)
            {
                Limits_140D10150 tLimits = pSettings->tLimits;
                if (tLimits.tMin.bHasValue)
                    pSlider->nMin = *(int*)tLimits.tMin.aStorage;
                if (tLimits.tMax.bHasValue)
                    pSlider->nMax = *(int*)tLimits.tMax.aStorage;
            }
        }
    }
    BindingArray_140D10150* pBindings = &pPanel->tBindings;
    if (pBindings->nSize == pBindings->nCapacity)
        pBindings->Reserve(pBindings->nCapacity + 1);
    UniquePtr_140D10150* pSlot = pBindings->pData + pBindings->nSize;
    new (pSlot) UniquePtr_140D10150(pBinding);
    ++pBindings->nSize;
    return pSlot->p;
}
