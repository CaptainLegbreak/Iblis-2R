extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern const char* g_0000000141C1A560;   // 0x0000000141C1A560
extern const char g_0000000141667130[];   // 0x0000000141667130 "Initialization Error"
extern const char g_0000000141667108[];   // 0x0000000141667108 "Failed to initialize data (corrupted?)."
int sub_0000000140B57420(char* szBuffer, unsigned __int64 nSize, const char* szFormat, ...);   // 0x0000000140B57420
void sub_000000014075F500(const char* szLogName, const char* szFormat, ...);   // 0x000000014075F500
void sub_000000014075F570();   // 0x000000014075F570
int sub_0000000140B3AD20(struct Window_140B3AD20* pWindow, void* pUnused, int nSeverity, const char* szText, const char* szCaption);   // 0x0000000140B3AD20

// The pending start-up error: a code and whether it is set.
struct InitError_14074FC40
{
    int nCode;                              // 0x00
    bool bPending;                          // 0x04
};

inline bool IsEmpty_14074FC40(const char* sz) { return !sz || !*sz; }
inline const char* OrEmpty_14074FC40(const char* sz) { return !IsEmpty_14074FC40(sz) ? sz : g_0000000141568C30; }

// Shows the "Initialization Error" box for a pending start-up error, logs it, and clears it.
// 0x000000014074FC40
void sub_000000014074FC40(void* pUnused1, void* pUnused2, InitError_14074FC40* pError)
{
    char szCaption[0x100];
    char szText[0x1000];
    const char* szTitle = OrEmpty_14074FC40(g_0000000141667130);
    const char* szBody = OrEmpty_14074FC40(g_0000000141667108);
    if (pError->bPending)
        sub_0000000140B57420(szText, sizeof(szText), "%s: %s\nError Code: %d\n", szTitle, szBody, pError->nCode);
    else
        sub_0000000140B57420(szText, sizeof(szText), "%s: %s\n", szTitle, szBody);
    sub_0000000140B57420(szCaption, sizeof(szCaption), "%s: %s", g_0000000141C1A560, szTitle);
    sub_000000014075F500(g_0000000141568C30, "%s", szText);
    sub_000000014075F570();
    sub_0000000140B3AD20(0, 0, 2, szText, szCaption);
    pError->bPending = false;
}
