unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Record_140140B20;
Record_140140B20* sub_0000000140140B20(Record_140140B20* pThis, Record_140140B20* pOther);   // 0x0000000140140B20
struct Element_1400964F0;
void sub_00000001400964F0(Element_1400964F0* pFirst, Element_1400964F0* pLast);   // 0x00000001400964F0
struct Object_140CC84C0;
void sub_0000000140CC9010(Object_140CC84C0* pObject);   // 0x0000000140CC9010
struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long action; };
void sub_0000000140CEC680(Widget*, WidgetEvent*);   // 0x0000000140CEC680
struct Input_140CEC8A0;
void sub_0000000140CEC8A0(Input_140CEC8A0* p);   // 0x0000000140CEC8A0

// A loot filter rule.
struct Rule_140CB5E00
{
    char aData[0x108];
};

struct Rules_140CB5E00
{
    Rule_140CB5E00* pData;                  // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline void Erase(unsigned long long nIndex)
    {
        Rule_140CB5E00* pDest = pData + nIndex;
        Rule_140CB5E00* pEnd = pData + nSize;
        for (Rule_140CB5E00* pSource = pDest + 1; pSource != pEnd; ++pDest, ++pSource)
            sub_0000000140140B20((Record_140140B20*)pDest, (Record_140140B20*)pSource);
        sub_00000001400964F0((Element_1400964F0*)pDest, (Element_1400964F0*)(pData + nSize));
        --nSize;
    }
};

struct Filter_140CB5E00
{
    void* p00;
    Rules_140CB5E00* pRules;                // 0x08
};

struct RulesPanel_140CB5E00
{
    char aUnk000[0x1A0];
    Object_140CC84C0* pList;                // 0x1A0
    Filter_140CB5E00* pFilter;              // 0x1A8
    char aUnk1B0[0x1B8 - 0x1B0];
    unsigned long long nSelected;           // 0x1B8
};

// Loot filter rules panel: the modal's delete-rule answer removes the selected rule (refreshing the list) and closes
// the modal; other events go to the base handler.
// 0x0000000140CB5E00
void sub_0000000140CB5E00(RulesPanel_140CB5E00* pThis, WidgetEvent* pEvent)
{
    if (pEvent->id == sub_00000001400649B0("ootFilterModalMessage", 0xaf64014c86022b6bull)
        && pEvent->action == sub_00000001400649B0("eleteRule", 0xaf63f94c86021dd3ull))
    {
        Rules_140CB5E00* pRules = pThis->pFilter->pRules;
        if (pRules && pThis->nSelected < pRules->nSize)
        {
            pRules->Erase(pThis->nSelected);
            if (pThis->pList)
                sub_0000000140CC9010(pThis->pList);
        }
        sub_0000000140CEC8A0((Input_140CEC8A0*)pThis);
        return;
    }
    sub_0000000140CEC680((Widget*)pThis, pEvent);
}
