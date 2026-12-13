// Enable callback: clears the current value, and when enabled with the expected id, takes the value stored with that id.
extern "C" int memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct Guid_140BBEA20
{
    unsigned long long aParts[2];
};

struct IdValue_140BBEA20
{
    Guid_140BBEA20 id;      // 0x00
    int nValue;             // 0x10
};

extern IdValue_140BBEA20 g_0000000141D1C6F8;   // 0x0000000141D1C6F8
extern int g_0000000141DEB11C;   // 0x0000000141DEB11C

// 0x0000000140BBEA20
int sub_0000000140BBEA20(const void* pSource, int nState, int nLevel, unsigned long long nAnyKeyword, unsigned long long nAllKeyword, const Guid_140BBEA20* pId)
{
    g_0000000141DEB11C = 0;
    if (nState == 1)
    {
        int nValue = 0;
        if (memcmp(&g_0000000141D1C6F8.id, pId, sizeof(Guid_140BBEA20)) == 0)
            nValue = g_0000000141D1C6F8.nValue;
        g_0000000141DEB11C = nValue;
    }
    return 0;
}
