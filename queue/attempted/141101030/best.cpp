struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Text_141101030 : String_140035890
{
    Text_141101030(const char* szText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, szText, nLength);
    }
    ~Text_141101030()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct String_0000000140BC1560
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;   // 0x10
    char aBuffer[0x10];   // 0x18
    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

bool sub_0000000141133390(const String_0000000140BC1560& tKey, const Text_141101030& tName, const Text_141101030& tValue, unsigned long long nValueSize);   // 0x0000000141133390

struct Token_141101030
{
    const char* pData;
    unsigned long long nSize;
};

struct Client_141101030
{
    char unk0x00[0x80];
    Token_141101030* (*pGetValue)(void* pObject);   // 0x80
};
extern Client_141101030* g_0000000141F40E20;   // 0x0000000141F40E20
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern Token_141101030 g_000000014198BDF8;   // 0x000000014198BDF8
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Launcher_141101030
{
    const char* szProduct;                  // 0x00
};

inline bool Write_141101030(Launcher_141101030* pLauncher, const Text_141101030& tValue)
{
    return sub_0000000141133390(String_0000000140BC1560("%s%s", "Software\\Blizzard Entertainment\\Battle.net\\Launch Options\\", pLauncher->szProduct), Text_141101030("WEB_TOKEN", 9), tValue, tValue.nSize);
}


// Writes an empty WEB_TOKEN value under the product's Battle.net launch key when no token is set.
// 0x0000000141101030
void sub_0000000141101030(void* pUnused, Launcher_141101030* pLauncher)
{
    int nUnused = 0;
    Token_141101030* pToken;
    if (g_0000000141F40E20)
    {
        Token_141101030* (*pGet)(void*) = g_0000000141F40E20->pGetValue;
        pToken = pGet(g_000000014198BDE8);
    }
    else
        pToken = &g_000000014198BDF8;
    Token_141101030 tToken = *pToken;
    tToken.pData == nullptr && Write_141101030(pLauncher, Text_141101030(g_00000001415F6C40, 0));
}
