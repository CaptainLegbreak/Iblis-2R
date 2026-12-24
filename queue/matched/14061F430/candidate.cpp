extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct TypeNode_14061F430
{
    char pad00[0x10];
    TypeNode_14061F430* pParent;    // 0x10
};

struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A();
    virtual TypeNode_14061F430* GetType();      // 0x58
};

struct Array_1402811F0;
struct Entry_140280AE0;
void sub_00000001402811F0(Array_1402811F0* pArray, void* const& pValue);   // 0x00000001402811F0

struct UI_14061F430
{
    char pad00[0x88];
    char tChildren[0x40];               // 0x88
    Widget* group;              // 0xC8
};

struct UI;
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
Widget* sub_000000014061F4E0(UI* pUI, const char* szName);   // 0x000000014061F4E0

struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_00000001405EBEE0();   // 0x00000001405EBEE0

inline Widget* Cast_14061F430(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    TypeNode_14061F430* pWanted = reinterpret_cast<TypeNode_14061F430*>(sub_00000001405EBEE0());
    for (TypeNode_14061F430* pType = pWidget->GetType(); pType; pType = pType->pParent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

// Finds the "GlobalData" child (creating and adding it when missing) and keeps it when it is of the focus manager type.
// 0x000000014061F430
void sub_000000014061F430(UI_14061F430* pThis)
{
    UI_14061F430* pUI = pThis;
    Widget* pWidget = sub_0000000140620140((UI*)pUI, "GlobalData");
    if (!pWidget)
    {
        Widget* pNew = sub_000000014061F4E0((UI*)pUI, "GlobalData");
        if (pNew)
        {
            sub_00000001402811F0(reinterpret_cast<Array_1402811F0*>(pUI->tChildren), *(void*const*)(reinterpret_cast<Entry_140280AE0* const*>(&pNew)));
            // non-original: compiler barrier, keeps the original order of the statements around it
            _ReadWriteBarrier();
            pWidget = pNew;
        }
    }
    if (pWidget)
    {
        TypeNode_14061F430* pWanted = reinterpret_cast<TypeNode_14061F430*>(sub_00000001405EBEE0());
        for (TypeNode_14061F430* pType = pWidget->GetType(); pType; pType = pType->pParent)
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
