// A runtime class: its parent class at 0x10.
struct Class_1401E0CB0
{
    char unk0x00[0x10];
    Class_1401E0CB0* pParent;               // 0x10
};

Class_1401E0CB0* sub_000000014021CE30();   // 0x000000014021CE30
// iblis: differs returns the runtime class in rax, which this caller compares against; the other unit ignores the result

struct Source_1401E0CB0
{
    int nKind;                              // 0x00
    char unk0x04[0x8 - 0x4];
    int nId;                                // 0x08
};

struct Widget_1401E0CB0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual Class_1401E0CB0* GetClass();    // 0x58

    char unk0x008[0x5C4 - 0x8];
    int nSourceId;                          // 0x5C4
    int nSourceKind;                        // 0x5C8
    char unk0x5CC[0x5D0 - 0x5CC];
    Source_1401E0CB0* pSource;              // 0x5D0
};

struct Owner_1401E0CB0
{
    char unk0x00[0x58];
    Widget_1401E0CB0** ppWidgets;           // 0x58
    unsigned long long nWidgets;            // 0x60
};

static __forceinline bool IsKindOf_1401E0CB0(Widget_1401E0CB0* pWidget, Class_1401E0CB0* pClass)
{
    for (Class_1401E0CB0* p = pWidget->GetClass(); p; p = p->pParent)
    {
        if (p == pClass)
            return true;
    }
    return false;
}

// Points every child of the 0x14021CE30 class at pSource (or at no source, kind 6).
// 0x00000001401E0CB0
void sub_00000001401E0CB0(Owner_1401E0CB0* pThis, Source_1401E0CB0* pSource)
{
    for (Widget_1401E0CB0** pp = pThis->ppWidgets, **ppEnd = pThis->ppWidgets + pThis->nWidgets; pp != ppEnd; ++pp)
    {
        Widget_1401E0CB0* pWidget = *pp;
        if (!pWidget)
            continue;
        Class_1401E0CB0* pClass = sub_000000014021CE30();
        if (!IsKindOf_1401E0CB0(pWidget, pClass))
            continue;
        if (pSource)
        {
            pWidget->nSourceId = pSource->nId;
            pWidget->nSourceKind = pSource->nKind;
        }
        else
        {
            pWidget->nSourceId = -1;
            pWidget->nSourceKind = 6;
        }
        pWidget->pSource = pSource;
    }
}
