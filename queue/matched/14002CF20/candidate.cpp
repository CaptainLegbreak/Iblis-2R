struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AD970();   // 0x00000001415AD970
void sub_0000000140087C50(const char* szArguments);   // 0x0000000140087C50
void sub_0000000140087D60();   // 0x0000000140087D60
void sub_00000001400881B0();   // 0x00000001400881B0
extern void* g_0000000141718A18[];   // 0x0000000141718A18
extern void* g_00000001417189B8[];   // 0x00000001417189B8
extern void* g_0000000141718A48[];   // 0x0000000141718A48
extern void* g_00000001417189E8[];   // 0x00000001417189E8
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// A function object: the callable lives inline; the low bit of the first word marks one without a callable.
struct Function_14002CF20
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

struct Command_14002CF20
{
    String_140035890 sName;                 // 0x00
    String_140035890 sHelp;                 // 0x28
    Function_14002CF20 tRun;                // 0x50
    Function_14002CF20 tComplete;           // 0x78
};
extern Command_14002CF20 g_0000000141E11690[4];   // 0x0000000141E11690
// iblis: differs the other unit keeps the array as plain bytes; these are its four commands

// Stands for the compiler's dynamic initializer (??__E) of the array of menu commands at 0x141E11690.
// 0x000000014002CF20
void sub_000000014002CF20()
{
    sub_000000014005CDA0(&g_0000000141E11690[0].sName, "exit", 4);
    sub_000000014005CDA0(&g_0000000141E11690[0].sHelp, "Close D2", 8);
    g_0000000141E11690[0].tRun.Set(g_0000000141718A18);
    g_0000000141E11690[0].tComplete.Clear();
    sub_000000014005CDA0(&g_0000000141E11690[1].sName, "open", 4);
    sub_000000014005CDA0(&g_0000000141E11690[1].sHelp, "Open a file", 11);
    g_0000000141E11690[1].tRun.Set(g_00000001417189B8, sub_0000000140087C50);
    g_0000000141E11690[1].tComplete.Set(g_0000000141718A48, sub_0000000140087D60);
    sub_000000014005CDA0(&g_0000000141E11690[2].sName, "pwd", 3);
    sub_000000014005CDA0(&g_0000000141E11690[2].sHelp, "Show the current working directory", 34);
    g_0000000141E11690[2].tRun.Set(g_00000001417189B8, sub_00000001400881B0);
    g_0000000141E11690[2].tComplete.Clear();
    sub_000000014005CDA0(&g_0000000141E11690[3].sName, "fps", 3);
    sub_000000014005CDA0(&g_0000000141E11690[3].sHelp, "Show the fps (in-game only)", 27);
    g_0000000141E11690[3].tRun.Set(g_00000001417189E8);
    g_0000000141E11690[3].tComplete.Clear();
    atexit(sub_00000001415AD970);
}
