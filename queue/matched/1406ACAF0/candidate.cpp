struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
// The type record of a UI class: its base type at +0x10.
struct EnumType_000000014014D5A0
{
    char aUnknown000[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90
struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

// The text box the text goes into.
struct Panel_1406770C0
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual EnumType_000000014014D5A0* GetType();   // slot 11 (+0x58)

    char aUnk08[0x88 - 0x08];
    char aText[0x28];                       // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
};

inline bool IsA_1406ACAF0(Panel_1406770C0* pBox, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pBox->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// One row of the text table: the text and its length.
struct TextEntry_1406ACAF0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    char aUnk10[0x28 - 0x10];
};
struct TextTable_1406ACAF0
{
    char aUnk000[0x1A8];
    TextEntry_1406ACAF0* pEntries;          // 0x1A8
    int nCount;                             // 0x1B0
};
struct Screen_1406ACAF0
{
    void* pVtbl;                            // 0x00
    TextTable_1406ACAF0* pTable;            // 0x08

    void sub_00000001406ACAF0(D2Object140D33A80Strc* pRoot, const int* pIndex);
};

// Puts row *pIndex of the text table into the "TextBox" under pRoot, if both exist, and refreshes the box.
// 0x00000001406ACAF0
void Screen_1406ACAF0::sub_00000001406ACAF0(D2Object140D33A80Strc* pRoot, const int* pIndex)
{
    int nIndex = *pIndex;
    if (nIndex < 0 || nIndex >= pTable->nCount)
        return;
    Panel_1406770C0* pBox = static_cast<Panel_1406770C0*>(((void*)UI_FindDescendantByName((Object_0000000140667550*)pRoot, "TextBox")));
    if (!pBox)
        return;
    EnumType_000000014014D5A0* pWanted = sub_0000000140675C90();
    if (!IsA_1406ACAF0(pBox, pWanted))
        return;
    const TextEntry_1406ACAF0& tEntry = pTable->pEntries[nIndex];
    sub_0000000140069E00((String_140035890*)pBox->aText, tEntry.pText, Param2_140069E00{ tEntry.nLength });
    pBox->sub_00000001406770C0();
}
