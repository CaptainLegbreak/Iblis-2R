struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
int isspace(int c);   // 0x00000001414F2580

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

struct Command_1407677E0
{
    char aUnk0x000[0x58];                   // 0x000
    const char* szName;                     // 0x058
    char aUnk0x060[0x2C0 - 0x60];           // 0x060
    void (*pfnRun)(const char* szArguments);   // 0x2C0
    void (*pfnHelp)(const char* szName);    // 0x2C8
    char aUnk0x2D0[0x2E8 - 0x2D0];          // 0x2D0
    unsigned long long hOwner;              // 0x2E8
};
struct Console_1407677E0;
Command_1407677E0* sub_00000001407679A0(Console_1407677E0* pConsole, const char* szName);   // 0x00000001407679A0
int sub_0000000140766C60(unsigned long long nKey, void* pArg);   // 0x0000000140766C60
int sub_0000000140766BC0(unsigned long long nKey, void* pArg);   // 0x0000000140766BC0

enum { RESULT_DONE = 0, RESULT_NO_TEXT = 4, RESULT_NOT_FOUND = 9 };

inline bool CPHandleIsValid(unsigned long long h) { return h != 0 && h != (unsigned long long)-1; }
inline const char* SkipBlanks(const char* sz)
{
    while (sz)
    {
        const char c = *sz;
        if (c < 1 || !isspace(c))
            break;
        ++sz;
    }
    return sz;
}
inline void ReadWord(String_1400357E0& tWord, const char* sz)
{
    tWord.assign(g_0000000141568C30, 0);
    const char* p = sz;
    while (*p && (*p < 0 || !isspace(*p)))
        ++p;
    tWord.append(sz, p - sz);
}
inline int RunCommand(Command_1407677E0* pCommand, const char* szArguments, bool bHelp)
{
    int nResult = RESULT_DONE;
    bool bRun = pCommand->pfnRun != nullptr;
    bool bShowHelp = pCommand->pfnHelp != nullptr;
    if (CPHandleIsValid(pCommand->hOwner))
    {
        if (bHelp)
        {
            nResult = sub_0000000140766C60(pCommand->hOwner, (void*)szArguments);
            bShowHelp = bShowHelp && nResult == RESULT_NOT_FOUND;
        }
        else
        {
            nResult = sub_0000000140766BC0(pCommand->hOwner, (void*)szArguments);
            bRun = bRun && nResult == RESULT_NOT_FOUND;
        }
    }
    if (bHelp && bShowHelp)
    {
        pCommand->pfnHelp(pCommand->szName);
        nResult = RESULT_DONE;
    }
    else if (!bHelp && bRun)
    {
        pCommand->pfnRun(szArguments);
        nResult = RESULT_DONE;
    }
    return nResult;
}

// Runs a line of the console: the first word is the command, the rest goes to it. With the flag set the command shows its help.
// 0x00000001407677E0
int sub_00000001407677E0(Console_1407677E0* pConsole, const char* szLine, bool bHelp)
{
    szLine = SkipBlanks(szLine);
    if (!szLine)
        return RESULT_NO_TEXT;
    int nResult = RESULT_NOT_FOUND;
    String_1400357E0 tName(g_0000000141568C30, 0);
    ReadWord(tName, szLine);
    Command_1407677E0* const pCommand = sub_00000001407679A0(pConsole, tName.pData);
    if (pCommand)
    {
        RunCommand(pCommand, SkipBlanks(szLine + tName.nSize), bHelp);
        nResult = RESULT_DONE;
    }
    return nResult;
}
