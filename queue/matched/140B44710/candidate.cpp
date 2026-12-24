// Enable callback: clears the current value, and when enabled with the expected id, takes the value stored with that id.

#include <cstring>

struct Guid_140B44710
{
    unsigned long long aParts[2];
};

struct IdValue_140B44710
{
    Guid_140B44710 id;      // 0x00
    int nValue;             // 0x10
};

extern IdValue_140B44710 g_0000000141C2D428;   // 0x0000000141C2D428
extern int g_0000000141CFBED4;   // 0x0000000141CFBED4

// 0x0000000140B44710
int sub_0000000140B44710(const void* pSource, int nState, int nLevel, unsigned long long nAnyKeyword, unsigned long long nAllKeyword, const Guid_140B44710* pId)
{
    g_0000000141CFBED4 = 0;
    if (nState == 1)
    {
        int nValue = 0;
        if (memcmp(&g_0000000141C2D428.id, pId, sizeof(Guid_140B44710)) == 0)
            nValue = g_0000000141C2D428.nValue;
        g_0000000141CFBED4 = nValue;
    }
    return 0;
}
