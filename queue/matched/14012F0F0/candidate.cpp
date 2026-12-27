struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14012EB10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_14012EB10(const String_14012EB10& tOther);
    __forceinline ~String_14012EB10()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Entry_14012F310;
struct Json_14012F310;
Entry_14012F310* sub_0000000140758E30(Json_14012F310* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30
String_14012EB10 sub_000000014047A260();   // 0x000000014047A260
// iblis: differs the same objects under the type names this unit uses
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0
bool sub_000000014012F310();   // 0x000000014012F310
bool sub_000000014012E2D0(Entry_14012F310* pSource, void* pBindings, const void* pDefaults);   // 0x000000014012E2D0
// iblis: differs the same objects under the type names this unit uses
extern char g_00000001418F9F30[];   // 0x00000001418F9F30
extern char g_00000001418F93D0[];   // 0x00000001418F93D0
extern char g_00000001418F8E40[];   // 0x00000001418F8E40
extern char g_00000001418FA580[];   // 0x00000001418FA580
// iblis: differs the same objects under the type names this unit uses

// A key file's name: the player's, the character's number when there is one, and the ending.
static __forceinline void FormatName(char* szPath, unsigned long long nSize, const char* szPlayer, const char* szId, const char* szEnding)
{
    // non-original: a loop that leaves no code; it only decides which of two registers the compiler picks
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (szId)
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s%s", szPlayer, szId, szEnding);
    else
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s", szPlayer, szEnding);
}

inline bool IsOffline()
{
    return false;
}

inline const void* CONFIG_GetDefaultKeys(int nSet)
{
    switch (nSet)
    {
    case 2:
        return sub_000000014012F310() ? g_00000001418F9F30 : g_00000001418F93D0;
    case 1:
        return g_00000001418F8E40;
    case 0:
    default:
        return g_00000001418F93D0;
    }
}

// What the caller's lambda holds on to.
struct LoadKeys_14012F0F0
{
    const bool* pbOwnFolder;                // 0x00
    const char* const* pszPlayer;           // 0x08
    bool* pbOldFile;                        // 0x10
    const int* pnDefaultSet;                // 0x18

    void sub_000000014012F0F0(Json_14012F310* pContents) const;
};

// Reads the player's key file. Off the settings folder its name holds the character's number, and the older one without
// the number is read when that is missing.
// 0x000000014012F0F0
void LoadKeys_14012F0F0::sub_000000014012F0F0(Json_14012F310* pContents) const
{
    const char* const szEnding = *pbOwnFolder ? ".key" : ".keyo";
    const bool bQuiet = !*pbOwnFolder && !IsOffline();
    char szPath[0x30C];
    FormatName(szPath, sizeof(szPath), *pszPlayer, !*pbOwnFolder ? sub_000000014047A260().pData : "", szEnding);
    Entry_14012F310* pFile = sub_0000000140758E30(pContents, szPath, bQuiet);
    if (!pFile)
    {
        const char* const* p = pszPlayer;
        FormatName(szPath, sizeof(szPath), *p, nullptr, szEnding);
        pFile = sub_0000000140758E30(pContents, szPath, bQuiet);
        *pbOldFile = !*pbOwnFolder && pFile;
    }
    sub_000000014012E2D0(pFile, g_00000001418FA580, CONFIG_GetDefaultKeys(*pnDefaultSet));
}
