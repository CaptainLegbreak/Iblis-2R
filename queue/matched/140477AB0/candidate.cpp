extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
bool sub_00000001404776E0(bool bFirst);   // 0x00000001404776E0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8
extern char g_00000001418E548F;    // 0x00000001418E548F
extern char g_00000001418F9EE7;    // 0x00000001418F9EE7
extern char g_00000001418E548E;    // 0x00000001418E548E
extern char g_00000001418F9EE6;    // 0x00000001418F9EE6

inline void SetHotkey_140477AB0(char& cOut, unsigned short wKey, void* pDefault, char cFallback)
{
    const char* szText = static_cast<const char*>(sub_0000000140477C70(wKey, pDefault));
    if (strlen(szText) > 1)
        cOut = cFallback;
    else
        cOut = *szText;
}

// 0x0000000140477AB0
bool sub_0000000140477AB0()
{
    if (!sub_00000001404776E0(true) || !sub_00000001404776E0(false))
        return false;
    void* pDefault = g_00000001419018F8;
    SetHotkey_140477AB0(g_00000001418E548F, 0x14D0, pDefault, 'K');
    SetHotkey_140477AB0(g_00000001418F9EE7, 0x14D1, pDefault, 'M');
    SetHotkey_140477AB0(g_00000001418E548E, 0x14D2, pDefault, 'B');
    const char* szText = static_cast<const char*>(sub_0000000140477C70(0x14D3, pDefault));
    if (strlen(szText) > 1)
    {
        g_00000001418F9EE6 = 'T';
        return true;
    }
    g_00000001418F9EE6 = *szText;
    return true;
}
