struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F280();   // 0x000000014151F280
void sub_0000000140078E00(const char* szArguments);   // 0x0000000140078E00
void sub_0000000140078F10();   // 0x0000000140078F10
void sub_0000000140079360();   // 0x0000000140079360
extern void* g_000000014162CAF0[];   // 0x000000014162CAF0
extern void* g_000000014162CA90[];   // 0x000000014162CA90
extern void* g_000000014162CB20[];   // 0x000000014162CB20
extern void* g_000000014162CAC0[];   // 0x000000014162CAC0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// A function object: the callable lives inline; the low bit of the first word marks one without a callable.
struct Function_14002CDD0
{
    void* aWords[5];                        // 0x00

    __forceinline void Clear()
    {
        memset(aWords, 0, sizeof(aWords));
        aWords[0] = (void*)1;
    }
    __forceinline void Set(void** pVtbl) { aWords[0] = pVtbl; }
    template <class F> __forceinline void Set(void** pVtbl, F* pfn)
    {
        aWords[1] = (void*)pfn;
        aWords[0] = pVtbl;
    }
};

struct Command_14002CDD0
{
    String_1400357E0 sName;                 // 0x00
    String_1400357E0 sHelp;                 // 0x28
    Function_14002CDD0 tRun;                // 0x50
    Function_14002CDD0 tComplete;           // 0x78
};
extern Command_14002CDD0 g_0000000141D22450[4];   // 0x0000000141D22450
// iblis: differs the other unit keeps the array as plain bytes; these are its four commands

// Stands for the compiler's dynamic initializer (??__E) of the array of menu commands at 0x141D22450.
// 0x000000014002CDD0
void sub_000000014002CDD0()
{
    sub_000000014005CDB0(&g_0000000141D22450[0].sName, "exit", 4);
    sub_000000014005CDB0(&g_0000000141D22450[0].sHelp, "Close D2", 8);
    g_0000000141D22450[0].tRun.Set(g_000000014162CAF0);
    g_0000000141D22450[0].tComplete.Clear();
    sub_000000014005CDB0(&g_0000000141D22450[1].sName, "open", 4);
    sub_000000014005CDB0(&g_0000000141D22450[1].sHelp, "Open a file", 11);
    g_0000000141D22450[1].tRun.Set(g_000000014162CA90, sub_0000000140078E00);
    g_0000000141D22450[1].tComplete.Set(g_000000014162CB20, sub_0000000140078F10);
    sub_000000014005CDB0(&g_0000000141D22450[2].sName, "pwd", 3);
    sub_000000014005CDB0(&g_0000000141D22450[2].sHelp, "Show the current working directory", 34);
    g_0000000141D22450[2].tRun.Set(g_000000014162CA90, sub_0000000140079360);
    g_0000000141D22450[2].tComplete.Clear();
    sub_000000014005CDB0(&g_0000000141D22450[3].sName, "fps", 3);
    sub_000000014005CDB0(&g_0000000141D22450[3].sHelp, "Show the fps (in-game only)", 27);
    g_0000000141D22450[3].tRun.Set(g_000000014162CAC0);
    g_0000000141D22450[3].tComplete.Clear();
    atexit(sub_000000014151F280);
}
