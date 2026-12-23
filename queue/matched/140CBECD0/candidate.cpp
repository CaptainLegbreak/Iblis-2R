#include <cstring>

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Control;
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

extern int g_0000000141D68240;   // 0x0000000141D68240

// One of the eight states and the name of its label text.
struct StateName_140CBECD0
{
    const char* pszName;
    void* pUnused;
};
extern const StateName_140CBECD0 g_00000001416B2D10[8];   // 0x00000001416B2D10

inline unsigned long long Length_140CBECD0(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

struct Label_140CBECD0
{
    char pad000[0x57A];
    bool bShown;                            // 0x57A
    char pad57B[0xA88 - 0x57B];
    int nState;                             // 0xA88
    char padA8C[0x04];
    char tText[0x28];                       // 0xA90
};

// Sets the label's state and its text from the state's name; state 3 also shows the label unless that is turned off.
// 0x0000000140CBECD0
void sub_0000000140CBECD0(Label_140CBECD0* pLabel, int nState)
{
    if ((unsigned int)nState > 7)
        return;
    pLabel->nState = nState;
    const char* pszName = g_00000001416B2D10[nState].pszName;
    StringView_1401EB9D0 tName = { pszName, Length_140CBECD0(pszName) };
    const char* pszText = (const char*)sub_00000001404C3C50(&tName);
    void* pText = pLabel->tText;
    ((String_140035890*)pText)->assign(pszText, Length_140CBECD0(pszText));
    if (nState == 3 && !g_0000000141D68240)
    {
        pLabel->bShown = true;
        sub_000000014066E050(reinterpret_cast<Control*>(pLabel));
    }
}
