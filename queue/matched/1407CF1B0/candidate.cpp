// Console command for one cvar: with a value argument it sets the cvar (unless it is read-only), parses the new
// text as a float and an int, bumps its revision and notifies; then it prints the cvar's state.
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct Array_6818C0{String_140035890* data;unsigned long long size,capacity;};
void sub_00000001406818C0(Array_6818C0* p,const String_140035890* begin,const String_140035890* end); // 0x00000001406818C0
struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

double sub_0000000141584370(const char* szText);   // 0x0000000141584370
// iblis: differs atof: the verified unit declares it as a void forwarder; here its double result is read
int sub_00000001415762C0(const char* szText);   // 0x00000001415762C0
void sub_00000001400B07D0(const char* szFormat, ...);   // 0x00000001400B07D0

struct CVar_1407CF1B0
{
    const char* szName;                     // 0x00
    char unk0x08[0x78 - 0x08];
    unsigned int nFlags;                    // 0x78
    bool HasFlag(int n) const { return (nFlags >> n) & 1; }
    int nRevision;                          // 0x7C
    char unk0x80[0x88 - 0x80];
    char* szValue;                          // 0x88
    char unk0x90[0xB0 - 0x90];
    float fValue;                           // 0xB0
    int nValue;                             // 0xB4
};
CVar_1407CF1B0* sub_00000001407CE520(const char* szName);   // 0x00000001407CE520
void sub_00000001407CEB80(CVar_1407CF1B0* pCVar, const char* szValue);   // 0x00000001407CEB80
void sub_00000001407CDAA0(CVar_1407CF1B0* pCVar);   // 0x00000001407CDAA0

struct ArgList_1407CF1B0 : Array_6818C0
{
    // non-original: an int loop gives the vectorised movdqu clear the game has
    ArgList_1407CF1B0() { int* p = (int*)this; for (int i = 0; i < 6; ++i) p[i] = 0; capacity = 0; }
};

struct Args_1407CF1B0
{
    const String_140035890* pData;          // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x00000001407CF1B0
void sub_00000001407CF1B0(void* pCommand, const Args_1407CF1B0* pArgs)
{
    ArgList_1407CF1B0 tArgs;
    sub_00000001406818C0(&tArgs, pArgs->pData, pArgs->pData + pArgs->nCount);
    String_140035890* pTokens = tArgs.data;
    CVar_1407CF1B0* pCVar = sub_00000001407CE520(pTokens[0].pData);
    if (pCVar->HasFlag(1))
        sub_00000001400B07D0("CVar %s: '%s' (read only)", pCVar->szName, pCVar->szValue);
    else if (tArgs.size > 1)
    {
        sub_00000001407CEB80(pCVar, pTokens[1].pData);
        pCVar->fValue = (float)sub_0000000141584370(pCVar->szValue);
        pCVar->nValue = sub_00000001415762C0(pCVar->szValue);
        ++pCVar->nRevision;
        sub_00000001407CDAA0(pCVar);
        sub_00000001400B07D0("Set CVar %s to '%s'", pCVar->szName, pCVar->szValue);
    }
    else
        sub_00000001400B07D0("CVar %s: '%s'", pCVar->szName, pCVar->szValue);
    sub_000000014005CC30((Array_14005CC30*)&tArgs);
}
