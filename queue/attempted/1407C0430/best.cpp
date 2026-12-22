extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char* g_0000000141D09730;   // 0x0000000141D09730
extern const char g_0000000141753DA0[];   // 0x0000000141753DA0 "Initialization Error"
extern const char g_0000000141753D78[];   // 0x0000000141753D78 "Failed to initialize data (corrupted?)."
int sub_0000000140BD20D0(char* szBuffer, unsigned __int64 nSize, const char* szFormat, ...);   // 0x0000000140BD20D0
void sub_00000001407D0440(const char* szLogName, const char* szFormat, ...);   // 0x00000001407D0440
void sub_00000001407D04B0();   // 0x00000001407D04B0
int sub_0000000140BB4C90(struct Window_140BB4C90* pWindow, void* pUnused, int nSeverity, const char* szText, const char* szCaption);   // 0x0000000140BB4C90

// The pending start-up error: a code and whether it is set.
struct InitError_1407C0430
{
    int nCode;                              // 0x00
    bool bPending;                          // 0x04
};

inline bool IsEmpty_1407C0430(const char* sz) { return !sz || !*sz; }
inline const char* OrEmpty_1407C0430(const char* sz) { return !IsEmpty_1407C0430(sz) ? sz : g_00000001415F6C40; }

// Shows the "Initialization Error" box for a pending start-up error, logs it, and clears it.
// 0x00000001407C0430
void sub_00000001407C0430(void* pUnused1, void* pUnused2, InitError_1407C0430* pError)
{
    char szCaption[0x100];
    char szText[0x1000];
    const char* szTitle = OrEmpty_1407C0430(g_0000000141753DA0);
    const char* szBody = OrEmpty_1407C0430(g_0000000141753D78);
    if (pError->bPending)
        sub_0000000140BD20D0(szText, sizeof(szText), "%s: %s\nError Code: %d\n", szTitle, szBody, pError->nCode);
    else
        sub_0000000140BD20D0(szText, sizeof(szText), "%s: %s\n", szTitle, szBody);
    sub_0000000140BD20D0(szCaption, sizeof(szCaption), "%s: %s", g_0000000141D09730, szTitle);
    sub_00000001407D0440(g_00000001415F6C40, "%s", szText);
    sub_00000001407D04B0();
    sub_0000000140BB4C90(0, 0, 2, szText, szCaption);
    pError->bPending = false;
}
