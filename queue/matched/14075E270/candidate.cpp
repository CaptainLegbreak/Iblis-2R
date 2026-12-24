// Console command for one cvar: with a value argument it sets the cvar (unless it is read-only), parses the new
// text as a float and an int, bumps its revision and notifies; then it prints the cvar's state.
struct String_1400357E0{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct Array_6818C0{String_1400357E0* data;unsigned long long size,capacity;};
void sub_0000000140611F10(Array_6818C0* p,const String_1400357E0* begin,const String_1400357E0* end); // 0x0000000140611F10
struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

double sub_00000001414F5C50(const char* szText);   // 0x00000001414F5C50
// iblis: differs atof: the verified unit declares it as a void forwarder; here its double result is read
int atoi(const char* szText);   // 0x00000001414E7C80
void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0

struct CVar_14075E270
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
void* sub_000000014075D5E0(const char* szName);   // 0x000000014075D5E0
void sub_000000014075DC40(CVar_14075E270* pCVar, const char* szValue);   // 0x000000014075DC40
void sub_000000014075CB60(CVar_14075E270* pCVar);   // 0x000000014075CB60

struct ArgList_14075E270 : Array_6818C0
{
    // non-original: an int loop gives the vectorised movdqu clear the game has
    ArgList_14075E270() { int* p = (int*)this; for (int i = 0; i < 6; ++i) p[i] = 0; capacity = 0; }
};

struct Args_14075E270
{
    const String_1400357E0* pData;          // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x000000014075E270
void sub_000000014075E270(void* pCommand, const Args_14075E270* pArgs)
{
    ArgList_14075E270 tArgs;
    sub_0000000140611F10(&tArgs, pArgs->pData, pArgs->pData + pArgs->nCount);
    String_1400357E0* pTokens = tArgs.data;
    CVar_14075E270* pCVar = ((CVar_14075E270*)sub_000000014075D5E0(pTokens[0].pData));
    if (pCVar->HasFlag(1))
        sub_000000014009F9C0("CVar %s: '%s' (read only)", pCVar->szName, pCVar->szValue);
    else if (tArgs.size > 1)
    {
        sub_000000014075DC40(pCVar, pTokens[1].pData);
        pCVar->fValue = (float)sub_00000001414F5C50(pCVar->szValue);
        pCVar->nValue = atoi(pCVar->szValue);
        ++pCVar->nRevision;
        sub_000000014075CB60(pCVar);
        sub_000000014009F9C0("Set CVar %s to '%s'", pCVar->szName, pCVar->szValue);
    }
    else
        sub_000000014009F9C0("CVar %s: '%s'", pCVar->szName, pCVar->szValue);
    sub_000000014005CC40((Array_14005CC40*)&tArgs);
}
