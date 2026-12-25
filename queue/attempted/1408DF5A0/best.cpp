#include <cstring>
struct Text_1408DF5A0
{
    char pad00[0x10];
    int nFlags;                             // 0x10
    char pad14[0x0C];
    union
    {
        const char* pText;                  // 0x20
        char aText[8];
    };

    const char* Get() const { return nFlags < 0 ? pText : aText; }
};
struct Name_1408DF5A0
{
    Text_1408DF5A0* p;

    bool operator==(const char* szOther) const
    {
        if (p)
        {
            if (szOther)
                return p->Get() == szOther || strcmp(p->Get(), szOther) == 0;
            return *p->Get() == 0;
        }
        return !szOther || !*szOther;
    }
};
struct Attribute_1408DF5A0
{
    char pad000[0x50];
    Name_1408DF5A0 tName;                    // 0x050
    char pad058[0x108 - 0x58];
    void* pValue;                           // 0x108
};
struct List_1408DF5A0
{
    char pad00[0x98];
    Attribute_1408DF5A0** ppItems;           // 0x98
    unsigned int nCount;                    // 0xA0
};
struct Descriptor_1408DF5A0
{
    char pad00[0x78];
    List_1408DF5A0* pList;                   // 0x78
};
struct Instance_1408DF5A0
{
    char pad00[0x38];
    unsigned int nState;                    // 0x38
    Descriptor_1408DF5A0* pDescriptor;       // 0x40
};
inline bool IsDead(Instance_1408DF5A0* p) { return (p->nState & 0x80000000) != 0; }
struct Effect_1408DF5A0
{
    char pad00[0x10];
    Instance_1408DF5A0* pInstance;           // 0x10
    bool bAlive;                            // 0x18

    bool IsAlive() const { return pInstance ? !(bool)(pInstance->nState >> 31) : bAlive; }
};
struct Key_1408DF5A0
{
    char pad00[0x18];
    char aText[1];                          // 0x18
};
extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60
bool sub_0000000140E81930(Instance_1408DF5A0* pInstance, unsigned int nId, const void* pValue);   // 0x0000000140E81930

inline unsigned int Find_1408DF5A0(const List_1408DF5A0* pList, const char* szName)
{
    if (!pList)
        return g_0000000141C48F60;
    const unsigned int nCount = pList->nCount;
    Attribute_1408DF5A0** const ppItems = pList->ppItems;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Attribute_1408DF5A0* pItem = ppItems[i];
        if (pItem && pItem->pValue && pItem->tName == szName)
            return i;
    }
    return g_0000000141C48F60;
}

// Sets the attribute of that name in the effect.
// 0x00000001408DF5A0
bool sub_00000001408DF5A0(Effect_1408DF5A0* pThis, Key_1408DF5A0** ppName, const void* pValue)
{
    if (!pThis->IsAlive() || !pThis->pInstance)
        return false;
    return sub_0000000140E81930(pThis->pInstance, Find_1408DF5A0(pThis->pInstance->pDescriptor->pList, (*ppName)->aText), pValue);
}
