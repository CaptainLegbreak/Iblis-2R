// A runtime class: its parent class at 0x10.
struct Class_140CEDBD0
{
    char unk0x00[0x10];
    Class_140CEDBD0* pParent;               // 0x10
};

Class_140CEDBD0* sub_00000001401F2B80();   // 0x00000001401F2B80
// iblis: differs returns the runtime class in rax, which this caller compares against; the other unit ignores the result

struct Source_140CEDBD0
{
    int nKind;                              // 0x00
    char unk0x04[0x8 - 0x4];
    int nId;                                // 0x08
};

struct Widget_140CEDBD0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual Class_140CEDBD0* GetClass();    // 0x58

    char unk0x008[0x5C4 - 0x8];
    int nSourceId;                          // 0x5C4
    int nSourceKind;                        // 0x5C8
    char unk0x5CC[0x5D0 - 0x5CC];
    Source_140CEDBD0* pSource;              // 0x5D0
};

struct Owner_140CEDBD0
{
    char unk0x00[0x58];
    Widget_140CEDBD0** ppWidgets;           // 0x58
    unsigned long long nWidgets;            // 0x60
};

static __forceinline bool IsKindOf_140CEDBD0(Widget_140CEDBD0* pWidget, Class_140CEDBD0* pClass)
{
    for (Class_140CEDBD0* p = pWidget->GetClass(); p; p = p->pParent)
    {
        if (p == pClass)
            return true;
    }
    return false;
}

// Points every child of the 0x1401F2B80 class at pSource (or at no source, kind 6).
// 0x0000000140CEDBD0
void sub_0000000140CEDBD0(Owner_140CEDBD0* pThis, Source_140CEDBD0* pSource)
{
    for (Widget_140CEDBD0** pp = pThis->ppWidgets, **ppEnd = pThis->ppWidgets + pThis->nWidgets; pp != ppEnd; ++pp)
    {
        Widget_140CEDBD0* pWidget = *pp;
        if (!pWidget)
            continue;
        Class_140CEDBD0* pClass = sub_00000001401F2B80();
        if (!IsKindOf_140CEDBD0(pWidget, pClass))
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
