extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
bool sub_00000001404C35C0(bool bFirst);   // 0x00000001404C35C0
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
extern void* g_00000001419F0968;   // 0x00000001419F0968
extern char g_00000001419D446F;    // 0x00000001419D446F
extern char g_00000001419E8997;    // 0x00000001419E8997
extern char g_00000001419D446E;    // 0x00000001419D446E
extern char g_00000001419E8996;    // 0x00000001419E8996

inline void SetHotkey_1404C3990(char& cOut, unsigned short wKey, void* pDefault, char cFallback)
{
    const char* szText = static_cast<const char*>(sub_00000001404C3B50(wKey, pDefault));
    if (strlen(szText) > 1)
        cOut = cFallback;
    else
        cOut = *szText;
}

// 0x00000001404C3990
bool sub_00000001404C3990()
{
    if (!sub_00000001404C35C0(true) || !sub_00000001404C35C0(false))
        return false;
    void* pDefault = g_00000001419F0968;
    SetHotkey_1404C3990(g_00000001419D446F, 0x14D0, pDefault, 'K');
    SetHotkey_1404C3990(g_00000001419E8997, 0x14D1, pDefault, 'M');
    SetHotkey_1404C3990(g_00000001419D446E, 0x14D2, pDefault, 'B');
    const char* szText = static_cast<const char*>(sub_00000001404C3B50(0x14D3, pDefault));
    if (strlen(szText) > 1)
    {
        g_00000001419E8996 = 'T';
        return true;
    }
    g_00000001419E8996 = *szText;
    return true;
}
