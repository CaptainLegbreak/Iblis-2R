// The loading screen is built: gives its picture the texture for the first or a later act and hides its progress bar.
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the root and the found child are widgets here
struct EnumType_000000014014D5A0;
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
EnumType_000000014014D5A0* sub_0000000140674CD0();   // 0x0000000140674CD0
EnumType_000000014014D5A0* sub_0000000140674730();   // 0x0000000140674730
int sub_00000001404C3EA0();   // 0x00000001404C3EA0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
struct sub_000000014066C040_Panel;
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00
struct Text_14018B970
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char pad10[0x18];
};
struct Image_14018B970 : Widget
{
    char pad68[0x88 - 0x68];
    void* pTexture;                         // 0x88
    int nFrame;                             // 0x90
    char pad94[0x108 - 0x94];
    char tFile[0x28];                       // 0x108
    char tTexture[0x18];                    // 0x130

    __forceinline const char* SetFile(const Text_14018B970& tText)
    {
        reinterpret_cast<String_140035890*>(tFile)->assign(tText.pData, tText.nSize);
        return tText.pData;
    }
    __forceinline void SetTexture(const char* szFile)
    {
        sub_0000000140663BF0(tTexture, const_cast<char*>(szFile), nullptr);
        pTexture = tTexture;
        sub_000000014066BB00(reinterpret_cast<sub_000000014066C040_Panel*>(this));
    }
};
struct Panel_14018B970 : Widget
{
    char pad68[0x168 - 0x68];
    Image_14018B970* pImage;                        // 0x168
    Widget* pBar;                           // 0x170
    Widget* pBorder;                        // 0x178
    Text_14018B970 tFirst;                          // 0x180
    Text_14018B970 tLater;                          // 0x1A8
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_14018B970(Widget* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// 0x000000014018B970
void sub_000000014018B970(Panel_14018B970* pPanel)
{
    if (Widget* pImage = FindTyped_14018B970<WidgetType, sub_000000014066BE80>(pPanel, "LoadingScreenImage"))
    {
        pPanel->pImage = static_cast<Image_14018B970*>(pImage);
        const int nLater = sub_00000001404C3EA0();
        Image_14018B970* pPicture = pPanel->pImage;
        const char* szFile;
        if (!nLater)
            szFile = pPicture->SetFile(pPanel->tFirst);
        else
            szFile = pPicture->SetFile(pPanel->tLater);
        pPicture->SetTexture(szFile);
        pPanel->pImage->nFrame = 0;
    }
    if (Widget* pBar = FindTyped_14018B970<EnumType_000000014014D5A0, sub_0000000140674CD0>(pPanel, "LoadingBar"))
    {
        pPanel->pBar = pBar;
        pPanel->pBar->SetVisible(false);
        pPanel->pBar->SetEnabled(false);
    }
    if (Widget* pBorder = FindTyped_14018B970<EnumType_000000014014D5A0, sub_0000000140674730>(pPanel, "LoadingBarBorder"))
    {
        pPanel->pBorder = pBorder;
        pPanel->pBorder->SetVisible(false);
        pPanel->pBorder->SetEnabled(false);
    }
}
