extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct TypeNode_14068EF40
{
    char pad00[0x10];
    TypeNode_14068EF40* pParent;    // 0x10
};

struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A();
    virtual TypeNode_14068EF40* GetType();      // 0x58
};

struct Array_1402CA6E0;
struct Entry_1402C9FC0;
void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue);   // 0x00000001402CA6E0

struct UI_14068EF40
{
    char pad00[0x88];
    char tChildren[0x40];               // 0x88
    Widget* group;              // 0xC8
};

struct UI;
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
Widget* sub_000000014068EFF0(UI* pUI, const char* szName);   // 0x000000014068EFF0

struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_000000014065B830();   // 0x000000014065B830

inline Widget* Cast_14068EF40(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    TypeNode_14068EF40* pWanted = reinterpret_cast<TypeNode_14068EF40*>(sub_000000014065B830());
    for (TypeNode_14068EF40* pType = pWidget->GetType(); pType; pType = pType->pParent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

// Finds the "GlobalData" child (creating and adding it when missing) and keeps it when it is of the focus manager type.
// 0x000000014068EF40
void sub_000000014068EF40(UI_14068EF40* pThis)
{
    UI_14068EF40* pUI = pThis;
    Widget* pWidget = sub_000000014068FC60((UI*)pUI, "GlobalData");
    if (!pWidget)
    {
        Widget* pNew = sub_000000014068EFF0((UI*)pUI, "GlobalData");
        if (pNew)
        {
            sub_00000001402CA6E0(reinterpret_cast<Array_1402CA6E0*>(pUI->tChildren), *(void*const*)(reinterpret_cast<Entry_1402C9FC0* const*>(&pNew)));
            // non-original: compiler barrier, keeps the original order of the statements around it
            _ReadWriteBarrier();
            pWidget = pNew;
        }
    }
    if (pWidget)
    {
        TypeNode_14068EF40* pWanted = reinterpret_cast<TypeNode_14068EF40*>(sub_000000014065B830());
        for (TypeNode_14068EF40* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
            {
                // non-original: volatile store, keeps the original order of the statements around it
                *(decltype(pUI->group) volatile*)&pUI->group = pWidget;
                return;
            }
        }
    }
    pUI->group = nullptr;
}
