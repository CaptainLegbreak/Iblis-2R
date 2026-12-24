#include <cstring>

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
__declspec(noalias) void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs this unit's own types for the same values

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

inline unsigned long long Length_140C43A20(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

struct Label_140C43A20
{
    char pad000[0x57A];
    bool bShown;                            // 0x57A
    char pad57B[0x6E8 - 0x57B];
    int nX;                                 // 0x6E8
    int nY;                                 // 0x6EC
    int nWidth;                             // 0x6F0
    char pad6F4[0xA88 - 0x6F4];
    int nState;                             // 0xA88
    char padA8C[0x04];
    char tText[0x28];                       // 0xA90
    int nKeptX;                             // 0xAB8
    int nKeptY;                             // 0xABC
    int nKeptWidth;                         // 0xAC0
};

struct Object;
void sub_00000001405FD430(Object* pObject);   // 0x00000001405FD430
void sub_0000000140C43AF0(Label_140C43A20* pLabel, int nState);   // 0x0000000140C43AF0
// iblis: differs this unit's own types for the same values

// Sets the label's state and its text from the state's name; state 3 also shows the label unless that is turned off.
inline void SetState_140C43A20(Label_140C43A20* pLabel, int nState)
{
    if ((unsigned int)nState > 7)
        return;
    (&pLabel->nState)[0] = nState;
    const char* pszName = g_00000001415CCDA0[nState].pszName;
    StringView_1401A9400 tName = { pszName, Length_140C43A20(pszName) };
    const char* pszText = (const char*)sub_0000000140477D70(&tName);
    void* pText = pLabel->tText;
    sub_00000001400648B0(pText, pszText, Length_140C43A20(pszText));
    if (nState == 3 && !g_0000000141C7909C)
    {
        pLabel->bShown = true;
        sub_00000001405FE710(reinterpret_cast<Control*>(pLabel));
    }
}

// Keeps the label's place, puts its state back (state 0 when the kept one is not one of the eight) and refreshes it.
// 0x0000000140C43A20
void sub_0000000140C43A20(Label_140C43A20* pLabel)
{
    pLabel->nKeptX = pLabel->nX;
    pLabel->nKeptY = pLabel->nY;
    pLabel->nKeptWidth = pLabel->nWidth;
    const int nState = pLabel->nState;
    if ((unsigned int)nState <= 7)
        sub_0000000140C43AF0(pLabel, nState);
    else
        SetState_140C43A20(pLabel, 0);
    sub_00000001405FD430(reinterpret_cast<Object*>(pLabel));
}
