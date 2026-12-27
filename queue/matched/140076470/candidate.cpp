extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* pString);
extern "C" int strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strlen, strcmp)

struct SRWLock_140280340 { void* pPtr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(SRWLock_140280340* pLock);

template <unsigned long long N> __forceinline void SStrCopy(char (&szDest)[N], const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    nLength = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

#pragma pack(push, 1)
// The start-up parameters of the client, packed.
struct Params_140076470
{
    char pad000[4];
    int nGamma;                             // 0x004
    unsigned char nVSync;                   // 0x008
    char pad009[0x21 - 0x09];
    char szName21[0x18];                    // 0x021
    int nGameType;                          // 0x039
    char pad03D[0x45 - 0x3D];
    char szName45[0x18];                    // 0x045
    char szName5D[0x30];                    // 0x05D
    char pad08D;
    bool bClass3;                           // 0x08E
    bool bClass1;                           // 0x08F
    bool bClass2;                           // 0x090
    bool bClass4;                           // 0x091
    bool bClass5;                           // 0x092
    bool bClass6;                           // 0x093
    bool bClass7;                           // 0x094
    char szName95[0x3D];                    // 0x095
    char szNameD2[0x18];                    // 0x0D2
    int nAct;                               // 0x0EA
    bool bLog;                              // 0x0EE
    char pad0EF[2];
    int nF1;                                // 0x0F1
    char pad0F5[0xFD - 0xF5];
    unsigned char nFD;                      // 0x0FD
    char pad0FE[0x9CF - 0xFE];
    unsigned char n9CF;                     // 0x9CF
    unsigned short n9D0;                    // 0x9D0
};
struct Element_140076470
{
    char szName[0x3D];                      // 0x00
    unsigned char nClass;                   // 0x3D
    unsigned char n3E;                      // 0x3E
};
#pragma pack(pop)

void sub_000000014065D910(int nGamma);   // 0x000000014065D910
extern int g_0000000141999C38;   // 0x0000000141999C38
extern char g_0000000141C1C460[];   // 0x0000000141C1C460
void sub_000000014086C3A0(void* pObject, int bValue);   // 0x000000014086C3A0
extern char g_0000000141C79048[0x18];   // 0x0000000141C79048
extern short g_000000014189D08C;   // 0x000000014189D08C
extern char g_0000000141DD2320[0x3D];   // 0x0000000141DD2320
// non-original: static, because the link knew that nothing takes its address
static int g_0000000141C7909C;   // 0x0000000141C7909C
extern char g_0000000141C79080[0x18];   // 0x0000000141C79080
extern char g_0000000141C79020[0x20];   // 0x0000000141C79020
struct sub_000000014002CD60_Element { char szName[0x3F]; };
extern sub_000000014002CD60_Element g_0000000141D22240[8];   // 0x0000000141D22240
extern int g_PlayerIndex;   // 0x0000000141DD2314
int sub_0000000140065CA0(char* szBuffer, const char* szFormat, ...);   // 0x0000000140065CA0
extern int g_0000000141DEE970;   // 0x0000000141DEE970
struct _iobuf;
extern _iobuf* g_0000000141DEBFE8;   // 0x0000000141DEBFE8
extern bool g_0000000141DEBF75;   // 0x0000000141DEBF75
extern SRWLock_140280340 g_0000000141DEC7E8;   // 0x0000000141DEC7E8
_iobuf* sub_0000000140B408A0(const char* szPath, const char* szMode);   // 0x0000000140B408A0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
void sub_0000000140280340(int nA, int nB, int nC, int nD, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140280340
extern int g_00000001418F9934;   // 0x00000001418F9934
extern int g_0000000141C2D40C;   // 0x0000000141C2D40C

inline void SetVSync_140076470(int nValue)
{
    if (nValue != 255)
        g_0000000141999C38 = nValue;
    sub_000000014086C3A0(g_0000000141C1C460, g_0000000141999C38);
}
inline Element_140076470& GetElement_140076470(unsigned int n) { return (Element_140076470&)g_0000000141D22240[n]; }
inline void SetClass_140076470(unsigned int n, unsigned char nClass, unsigned char n3E)
{
    GetElement_140076470(n).nClass = nClass;
    GetElement_140076470(n).n3E = n3E;
}
inline int SetName_140076470(unsigned int n, const char* szName)
{
    return sub_0000000140065CA0(GetElement_140076470(n).szName, "%s", szName);
}
inline bool OpenLog_140076470(const char* szPath)
{
    if (g_0000000141DEBFE8)
        return true;
    g_0000000141DEBFE8 = sub_0000000140B408A0(szPath, "wt");
    if (!g_0000000141DEBFE8)
        return false;
    InitializeSRWLock(&g_0000000141DEC7E8);
    sub_0000000140280340(1, 8, 2, 0x80000, g_0000000141568C30, 0, "Log Started");
    return true;
}
inline void EnableLog_140076470()
{
    g_0000000141DEBF75 = true;
    OpenLog_140076470("d2log.txt");
}
inline void Set9934_140076470(int nValue)
{
    if (nValue)
        g_00000001418F9934 = nValue;

}

// Takes over what the start-up parameters say: names, class, game type, act and the log.
// 0x0000000140076470
int sub_0000000140076470(Params_140076470* pParams)
{
    if (pParams->nGamma)
        sub_000000014065D910(pParams->nGamma);
    if (pParams->nVSync != 255)
        SetVSync_140076470(pParams->nVSync);
    if (strcmp(pParams->szName21, "0"))
        SStrCopy(g_0000000141C79048, pParams->szName21);
    g_000000014189D08C = pParams->n9D0;
    SStrCopy(g_0000000141DD2320, pParams->szName45);
    g_0000000141C7909C = pParams->nGameType;
    if (strcmp(pParams->szName5D, "0"))
        SStrCopy(g_0000000141C79080, pParams->szName21);
    unsigned char nClass = 0;
    if (pParams->bClass3)
        nClass = 3;
    if (pParams->bClass1)
        nClass = 1;
    if (pParams->bClass2)
        nClass = 2;
    if (pParams->bClass4)
        nClass = 4;
    if (pParams->bClass5)
        nClass = 5;
    if (pParams->bClass6)
        nClass = 6;
    if (pParams->bClass7)
        nClass = 7;
    SetClass_140076470(0, nClass, pParams->n9CF);
    if (strcmp(pParams->szName95, "0"))
        SetName_140076470(g_PlayerIndex, pParams->szName95);
    SStrCopy(g_0000000141C79020, pParams->szNameD2);
    if (pParams->nAct)
        g_0000000141DEE970 = pParams->nAct - 1;
    if (pParams->bLog)
        EnableLog_140076470();
    if (pParams->nF1)
        g_00000001418F9934 = pParams->nF1;
    if (pParams->nFD)
        g_0000000141C2D40C = pParams->nFD;
    return 1;
}
