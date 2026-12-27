struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Array_1400E8220
{
    char* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390

// The four automap files kept for a character, by map seed.
struct MapHistory_1400A1990
{
    int nVersion;                           // 0x00
    int nNext;                              // 0x04
    int aSeeds[4];                          // 0x08
};

// One file of a save: its bytes behind a lock.
struct SaveFile_1400A1990
{
    void* pLock;                            // 0x00 (SRW lock)
    Array_1400E8220 tBuffer;                // 0x08
    char aUnknown20[0x58 - 0x20];
    int nState;                             // 0x58

    unsigned int Read(void* pDest, unsigned int nLength)
    {
        AcquireSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(this));
        if (tBuffer.nCount)
        {
            const unsigned int nRead = tBuffer.nCount < nLength ? static_cast<unsigned int>(tBuffer.nCount) : nLength;
            memcpy(pDest, tBuffer.pData, nRead);
            ReleaseSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(this));
            return nRead;
        }
        ReleaseSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(this));
        return 0;
    }
    void Write(const MapHistory_1400A1990& tValue)
    {
        AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
        const unsigned long long nCount = tBuffer.nCount;
        sub_0000000140121390(&tBuffer, nCount < sizeof(tValue) ? sizeof(tValue) : nCount);
        *reinterpret_cast<MapHistory_1400A1990*>(tBuffer.pData) = tValue;
        nState = 4;
        ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
    }
    void Cancel()
    {
        AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
        nState = 5;
        tBuffer.nCount = 0;
        ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
    }
};

struct Entry_14012F310;
struct Json_14012F310;
Entry_14012F310* sub_0000000140758E30(Json_14012F310* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30
struct Target_140080350;
struct Buffer_14075C6F0;
Buffer_14075C6F0* sub_0000000140758CE0(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758CE0
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0
int sub_000000014005F740(char* szBuffer, const char* szFormat, ...);   // 0x000000014005F740
int sub_00000001400A5C90(char* szBuffer, const char* szFormat, ...);   // 0x00000001400A5C90

extern int g_PlayerIndex;   // 0x0000000141DD2314
struct sub_000000014002CD60_Element { char szName[0x3F]; };
extern sub_000000014002CD60_Element g_0000000141D22240[8];   // 0x0000000141D22240
extern int g_0000000141C7909C;   // 0x0000000141C7909C
struct Map_1400A1990 { int nSeed; };
extern Map_1400A1990* g_0000000141C790A0;   // 0x0000000141C790A0
extern const char g_0000000141568C30[];   // 0x0000000141568C30

// The suffix of a character's files: characters of online games have their own.
inline const char* GetCharacterSuffix()
{
    return g_0000000141C7909C == 0 ? g_0000000141568C30 : "_onlinechar";
}

// A key file's name: the player's, the character's suffix, and the ending.
__forceinline void FormatName(char* szPath, unsigned long long nSize, const char* szPlayer, const char* szId, const char* szEnding)
{
    if (szEnding)
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s%s", szPlayer, szId, szEnding);
    else
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s", szPlayer, szId);
}

inline SaveFile_1400A1990* OpenFile(Target_140080350* pContainer, const char* szName)
{
    return reinterpret_cast<SaveFile_1400A1990*>(sub_0000000140758CE0(pContainer, szName, false));
}
inline void CancelMap(Target_140080350* pContainer, const char* szContainer, int nIndex)
{
    char szName[0x30C];
    sub_000000014005F740(szName, "%s.ma%d", szContainer, nIndex);
    if (SaveFile_1400A1990* pFile = reinterpret_cast<SaveFile_1400A1990*>(sub_0000000140758E30(reinterpret_cast<Json_14012F310*>(pContainer), szName, false)))
        pFile->Cancel();
}

// The automap file of the current map seed: a character keeps four, and the .map file says which seed each holds. An
// unknown seed takes the next slot in turn; a .map file of another version drops them all.
// 0x00000001400A1990
SaveFile_1400A1990* sub_00000001400A1990(Target_140080350* pContainer, SaveFile_1400A1990* pMapFile)
{
    const char* const szPlayer = g_0000000141D22240[static_cast<unsigned int>(g_PlayerIndex)].szName;
    char szContainer[0x30C];
    FormatName(szContainer, sizeof(szContainer), szPlayer, GetCharacterSuffix(), nullptr);
    char szName[0x30C];
    FormatName(szName, sizeof(szName), szPlayer, GetCharacterSuffix(), ".map");
    SaveFile_1400A1990* pHistoryFile = OpenFile(pContainer, szName);

    MapHistory_1400A1990 tHistory = {};
    int i = 0;
    if (pMapFile->Read(&tHistory, sizeof(tHistory)) == sizeof(tHistory) && tHistory.nVersion == 12)
    {
        for (; i < 4; ++i)
        {
            if (tHistory.aSeeds[i] == g_0000000141C790A0->nSeed)
                break;
        }
        if (i == 4)
        {
            i = tHistory.nNext++;
            tHistory.nNext %= 4;
            tHistory.aSeeds[i] = g_0000000141C790A0->nSeed;
            pHistoryFile->Cancel();
            CancelMap(pContainer, szContainer, i);
            pHistoryFile->Write(tHistory);
        }
    }
    else
    {
        tHistory.nVersion = 12;
        tHistory.nNext = 1;
        tHistory.aSeeds[0] = g_0000000141C790A0->nSeed;
        for (; i < 4; ++i)
        {
            CancelMap(pContainer, szContainer, i);
            pMapFile->Cancel();
        }
        pHistoryFile->Write(tHistory);
    }

    char szEnding[0x20];
    sub_00000001400A5C90(szEnding, ".ma%d", i);
    FormatName(szName, sizeof(szName), szPlayer, GetCharacterSuffix(), szEnding);
    return OpenFile(pContainer, szName);
}
