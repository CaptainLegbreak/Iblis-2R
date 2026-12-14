// Copies the text into the label string, refreshes the embedded widget, then takes the size from the widget's entry
// (from its source when it uses one).
struct Entry_1401EEFF0
{
    void* pOwner;   // +0x00
    int nValue;     // +0x08
    int nExtra;     // +0x0C
};

struct Source_1401EEFF0
{
    Entry_1401EEFF0 sub_0000000140667940();   // 0x0000000140667940
};

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Widget_0000000140CB9610
{
    virtual void Slot0();
    virtual void Refresh();                 // +0x08
    char pad08[0x28];
    Source_1401EEFF0* pSource;              // +0x30
    char pad38[0x1A];
    bool bUseSource;                        // +0x52
    char pad53[0x1D];
    Entry_1401EEFF0 tEntry;                 // +0x70

    Entry_1401EEFF0 GetEntry()
    {
        if (bUseSource)
            return pSource->sub_0000000140667940();
        return tEntry;
    }
};

struct Size_0000000140CB9610
{
    int nWidth;
    int nHeight;
};

struct Owner_0000000140CB9610
{
    char pad000[0x78];
    Size_0000000140CB9610 tSize;            // +0x78
    char pad080[0x558 - 0x80];
    Widget_0000000140CB9610 tWidget;        // +0x558
    char pad5D8[0x660 - 0x5D8];
    char aLabel[0x938 - 0x660];             // +0x660
    const char* pText;                      // +0x938
    unsigned long long nTextLength;         // +0x940
};

// 0x0000000140CB9610
void sub_0000000140CB9610(Owner_0000000140CB9610* pThis)
{
    sub_0000000140069E00(pThis->aLabel, pThis->pText, pThis->nTextLength);
    pThis->tWidget.Refresh();
    Entry_1401EEFF0 tEntry = pThis->tWidget.bUseSource ? pThis->tWidget.pSource->sub_0000000140667940() : pThis->tWidget.tEntry;
    pThis->tSize.nWidth = tEntry.nValue;
    pThis->tSize.nHeight = tEntry.nExtra;
}
