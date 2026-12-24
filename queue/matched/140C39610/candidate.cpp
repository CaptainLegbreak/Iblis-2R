unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Record_14011B700;
Record_14011B700* sub_000000014011B700(Record_14011B700* pThis, Record_14011B700* pOther);   // 0x000000014011B700
struct Element_140085EA0;
void sub_0000000140085EA0(Element_140085EA0* pFirst, Element_140085EA0* pLast);   // 0x0000000140085EA0
struct Object_140C4D2B0;
void sub_0000000140C4DE00(Object_140C4D2B0* pObject);   // 0x0000000140C4DE00
struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long action; };
void sub_0000000140C6BB70(Widget*, WidgetEvent*);   // 0x0000000140C6BB70
struct Input_140C6BD90;
void sub_0000000140C6BD90(Input_140C6BD90* p);   // 0x0000000140C6BD90

// A loot filter rule.
struct Rule_140C39610
{
    char aData[0x108];
};

struct Rules_140C39610
{
    Rule_140C39610* pData;                  // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline void Erase(unsigned long long nIndex)
    {
        Rule_140C39610* pDest = pData + nIndex;
        Rule_140C39610* pEnd = pData + nSize;
        for (Rule_140C39610* pSource = pDest + 1; pSource != pEnd; ++pDest, ++pSource)
            sub_000000014011B700((Record_14011B700*)pDest, (Record_14011B700*)pSource);
        sub_0000000140085EA0((Element_140085EA0*)pDest, (Element_140085EA0*)(pData + nSize));
        --nSize;
    }
};

struct Filter_140C39610
{
    void* p00;
    Rules_140C39610* pRules;                // 0x08
};

struct RulesPanel_140C39610
{
    char aUnk000[0x1A0];
    Object_140C4D2B0* pList;                // 0x1A0
    Filter_140C39610* pFilter;              // 0x1A8
    char aUnk1B0[0x1B8 - 0x1B0];
    unsigned long long nSelected;           // 0x1B8
};

// Loot filter rules panel: the modal's delete-rule answer removes the selected rule (refreshing the list) and closes
// the modal; other events go to the base handler.
// 0x0000000140C39610
void sub_0000000140C39610(RulesPanel_140C39610* pThis, WidgetEvent* pEvent)
{
    if (pEvent->id == sub_000000014005FAB0("ootFilterModalMessage", 0xaf64014c86022b6bull)
        && pEvent->action == sub_000000014005FAB0("eleteRule", 0xaf63f94c86021dd3ull))
    {
        Rules_140C39610* pRules = pThis->pFilter->pRules;
        if (pRules && pThis->nSelected < pRules->nSize)
        {
            pRules->Erase(pThis->nSelected);
            if (pThis->pList)
                sub_0000000140C4DE00(pThis->pList);
        }
        sub_0000000140C6BD90((Input_140C6BD90*)pThis);
        return;
    }
    sub_0000000140C6BB70((Widget*)pThis, pEvent);
}
