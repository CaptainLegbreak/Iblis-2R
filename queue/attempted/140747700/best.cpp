// iblis: std:c++17
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct sub_0000000140746EF0_Client
{
    char aUnk0x00[0x80];                    // 0x00
    void** (*pfnGetSlot)(void* pKey);       // 0x80
};
typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
struct Context_1401203D0;
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8

struct SteamApps_140747700
{
    virtual bool IsSubscribed();
    virtual bool IsLowViolence();
    virtual bool IsCybercafe();
    virtual bool IsVACBanned();
    virtual const char* GetCurrentGameLanguage();
};
extern char g_0000000141C43D28[];   // 0x0000000141C43D28
extern SteamApps_140747700* g_0000000141C43D38;   // 0x0000000141C43D38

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

extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
inline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct StringView_140747700
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template<int N> StringView_140747700(const char (&a)[N]) : pData(a), nSize(N - 1) {}
};
struct Text_140747700
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    Text_140747700(const char* sz) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), sz, Length(sz)); }
    ~Text_140747700()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline int Compare(const char* p, unsigned long long nOther) const
    {
for (int nOnce = 1; nOnce; --nOnce) {}
        const unsigned long long n = nSize > nOther ? nOther : nSize;
        for (int nOnce = 1; nOnce; --nOnce) {}
        if (n)
        {
            const char* const pThis = pData; const int nOrder = memcmp(pThis, p, n);
            if (nOrder)
                return nOrder;
        }
        
        return (int)nSize - (int)nOther;
    }
    __forceinline bool operator==(const StringView_140747700& t) const { return Compare(t.pData, t.nSize) == 0; }
};

inline void** GetClientSlot()
{
    if (g_0000000141E51BB0)
        return g_0000000141E51BB0->pfnGetSlot(g_000000014189CDE8);
    return (void**)&g_000000014189CDF8;
}
inline void** GetAppsSlot()
{
    if (g_0000000141E51BB0)
        return g_0000000141E51BB0->pfnGetSlot(g_0000000141C43D28);
    return (void**)&g_0000000141C43D38;
}

// The game's number for a language that Steam calls by name; -1 for one that the game does not have.
__forceinline int FindLanguage(const Text_140747700& tName)
{
    if (tName == "english")
        return 0;
    if (tName == "german")
        return 1;
    if (tName == "french")
        return 3;
    if (tName == "italian")
        return 4;
    if (tName == "koreana")
        return 5;
    if (tName == "spanish")
        return 2;
    if (tName == "tchinese")
        return 9;
    if (tName == "russian")
        return 7;
    if (tName == "japanese")
        return 11;
    if (tName == "portuguese")
        return 12;
    if (tName == "polish")
        return 6;
    if (tName == "brazilian")
        return 12;
    if (tName == "latam")
        return 10;
    if (tName == "schinese")
        return 8;
    return -1;
}

// The language that Steam runs the game in; -1 when Steam is not there or the game does not have the language.
// 0x0000000140747700
int sub_0000000140747700()
{
    if (!*GetClientSlot())
        return -1;
    SteamApps_140747700* const pApps = (SteamApps_140747700*)*GetAppsSlot();
    if (!pApps)
        return -1;
    const Text_140747700 tName(pApps->GetCurrentGameLanguage());
    
    return FindLanguage(tName);
}
