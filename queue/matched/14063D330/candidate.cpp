struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
// The type record of a UI class: its base type at +0x10.
struct EnumType_0000000140122310
{
    char aUnknown000[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_00000001406063D0();   // 0x00000001406063D0
struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

// The text box the text goes into.
struct Panel_140607800
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual EnumType_0000000140122310* GetType();   // slot 11 (+0x58)

    char aUnk08[0x88 - 0x08];
    char aText[0x28];                       // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};

inline bool IsA_14063D330(Panel_140607800* pBox, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pBox->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// One row of the text table: the text and its length.
struct TextEntry_14063D330
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    char aUnk10[0x28 - 0x10];
};
struct TextTable_14063D330
{
    char aUnk000[0x1A8];
    TextEntry_14063D330* pEntries;          // 0x1A8
    int nCount;                             // 0x1B0
};
struct Screen_14063D330
{
    void* pVtbl;                            // 0x00
    TextTable_14063D330* pTable;            // 0x08

    void sub_000000014063D330(D2Object140CB0CD0Strc* pRoot, const int* pIndex);
};

// Puts row *pIndex of the text table into the "TextBox" under pRoot, if both exist, and refreshes the box.
// 0x000000014063D330
void Screen_14063D330::sub_000000014063D330(D2Object140CB0CD0Strc* pRoot, const int* pIndex)
{
    int nIndex = *pIndex;
    if (nIndex < 0 || nIndex >= pTable->nCount)
        return;
    Panel_140607800* pBox = static_cast<Panel_140607800*>(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)pRoot, "TextBox")));
    if (!pBox)
        return;
    EnumType_0000000140122310* pWanted = sub_00000001406063D0();
    if (!IsA_14063D330(pBox, pWanted))
        return;
    const TextEntry_14063D330& tEntry = pTable->pEntries[nIndex];
    sub_00000001400648B0((String_1400357E0*)pBox->aText, tEntry.pText, Param2_1400648B0{ tEntry.nLength });
    pBox->sub_0000000140607800();
}
