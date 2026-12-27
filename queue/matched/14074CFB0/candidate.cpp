struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with room for 511 characters in place.
struct String511_14074CFB0
{
    String511_14074CFB0() : pData(aBuffer), nSize(0), nCapacity(0x80000000000001FFull) { aBuffer[0] = 0; }
    ~String511_14074CFB0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    const char* GetText() const { return pData; }

    char* pData;                    // 0x000
    unsigned long long nSize;       // 0x008
    unsigned long long nCapacity;   // 0x010  top bit: pData is the local buffer
    char aBuffer[512];              // 0x018
};

struct Object_14151EBD0;
void* sub_0000000140084AD0(void* pString, const char* szFormat, ...);   // 0x0000000140084AD0
void* sub_000000014005D330();   // 0x000000014005D330
void* sub_000000014005D0C0(const char* pszFormat, ...);   // 0x000000014005D0C0
void AppendTimestamp(void* pLog, const char* szSource, int nLevel, void* pArg, int nArg, const char* szText);   // 0x000000014005D0F0
void sub_000000014005D510(Object_14151EBD0* pObject);   // 0x000000014005D510
void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014074FDA0
bool sub_0000000140B530A0(void* a, void* b, void* c, void* d, int e, char* f);   // 0x0000000140B530A0
// iblis: differs the callee's result is used here
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern bool g_0000000141C43D70;   // 0x0000000141C43D70
extern bool g_0000000141CFB8D2;   // 0x0000000141CFB8D2

// Reports a failed assertion: to the log, once to the error reporter, and to the assertion dialog unless that is off.
// The answer is the dialog's: whether to break into the debugger.
// 0x000000014074CFB0
bool sub_000000014074CFB0(const char* szKind, const char* szExpression, const char* szMessage, const char* szFile, int nLine, char* pContext)
{
    String511_14074CFB0 tText;
    sub_0000000140084AD0(&tText, "\n*** %s ***\n%s\n%s\n", szKind, szExpression, szMessage);
    sub_000000014005D0C0("%s:%d %s", szFile, nLine, tText.pData);
    void* pLog = sub_000000014005D330();
    AppendTimestamp(pLog, g_0000000141568C30, 5, (void*)szFile, nLine, tText.pData);
    sub_000000014005D510((Object_14151EBD0*)sub_000000014005D330());
    if (g_0000000141C43D70)
    {
        ERRORMANAGER_RaiseErrorReport(5, szFile, nLine, "%s\n%s", szExpression, szMessage);
        g_0000000141C43D70 = false;
    }
    if (g_0000000141CFB8D2)
        return false;
    return sub_0000000140B530A0((void*)szKind, (void*)szExpression, (void*)szMessage, (void*)szFile, nLine, pContext);
}
