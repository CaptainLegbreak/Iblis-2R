#include <cstring>

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Control;
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710

extern int g_0000000141C7909C;   // 0x0000000141C7909C

// One of the eight states and the name of its label text.
struct StateName_140C43AF0
{
    const char* pszName;
    void* pUnused;
};
extern const StateName_140C43AF0 g_00000001415CCDA0[8];   // 0x00000001415CCDA0

inline unsigned long long Length_140C43AF0(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

struct Label_140C43AF0
{
    char pad000[0x57A];
    bool bShown;                            // 0x57A
    char pad57B[0xA88 - 0x57B];
    int nState;                             // 0xA88
    char padA8C[0x04];
    char tText[0x28];                       // 0xA90
};

// Sets the label's state and its text from the state's name; state 3 also shows the label unless that is turned off.
// 0x0000000140C43AF0
void sub_0000000140C43AF0(Label_140C43AF0* pLabel, int nState)
{
    if ((unsigned int)nState > 7)
        return;
    pLabel->nState = nState;
    const char* pszName = g_00000001415CCDA0[nState].pszName;
    StringView_1401A9400 tName = { pszName, Length_140C43AF0(pszName) };
    const char* pszText = (const char*)sub_0000000140477D70(&tName);
    void* pText = pLabel->tText;
    ((String_1400357E0*)pText)->assign(pszText, Length_140C43AF0(pszText));
    if (nState == 3 && !g_0000000141C7909C)
    {
        pLabel->bShown = true;
        sub_00000001405FE710(reinterpret_cast<Control*>(pLabel));
    }
}
