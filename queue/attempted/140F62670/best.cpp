// iblis: std:c++17
// Tests this node against its "ConnectedPins" component: the component's index is looked up by name in the type
// registry once (a function-local static; the registry's invalid index when absent) and offset by the registry's
// base, then the node's component of that index is passed to 0x1407F65C0 with the argument.
#include <string.h>

struct Type_140F62670
{
    char _unk0x00[0x30];
    const char* szName;                     // 0x30
};

struct Registry_140F62670
{
    char _unk0x00[0x1C];
    int nBase;                              // 0x1C
    Type_140F62670** ppTypes;               // 0x20
    unsigned int nCount;                    // 0x28
};
extern Registry_140F62670* g_0000000141E0ED90;   // 0x0000000141E0ED90
extern unsigned int g_0000000141D38140;   // 0x0000000141D38140

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline bool Eq(const char* a, const char* b) { long long d; do { d = *(const long long*)a - *(const long long*)b; if (d) break; d = (long long)*(const unsigned int*)(a + 8) - (long long)*(const unsigned int*)(b + 8); if (d) break; d = (long long)(unsigned char)a[12] - (long long)(unsigned char)b[12]; } while (0); _ReadWriteBarrier(); return d == 0; }
inline unsigned int FindType_140F62670(Registry_140F62670* pRegistry, const char* szName, int nLength)
{
    unsigned int nCount = pRegistry->nCount;
    Type_140F62670** ppTypes = pRegistry->ppTypes;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const char* szType = ppTypes[i]->szName;
        if (szType && (int)strlen(szType) == nLength && Eq(szName, szType))
            return i;
    }
    return g_0000000141D38140;
}

inline unsigned int GetComponentIndex_140F62670()
{
    Registry_140F62670* pRegistry = g_0000000141E0ED90;
    return pRegistry->nBase + FindType_140F62670(pRegistry, "ConnectedPins", 13);
}

inline unsigned int StaticIndex_140F62670()
{
    static unsigned int s_nIndex = GetComponentIndex_140F62670();
    return s_nIndex;
}

struct Components_140F62670
{
    char _unk0x00[0x30];
    void** ppComponents;                    // 0x30
};

struct Node_140F62670;
char sub_00000001407F65C0(Node_140F62670* pNode, void* pComponent, void* pArg);   // 0x00000001407F65C0

struct Node_140F62670
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual Components_140F62670* GetComponents();   // slot 5

    bool sub_0000000140F62670(void* pArg);
};

// 0x0000000140F62670
bool Node_140F62670::sub_0000000140F62670(void* pArg)
{
    unsigned int nIndex = StaticIndex_140F62670();
    return sub_00000001407F65C0(this, GetComponents()->ppComponents[nIndex], pArg) != 0;
}
