// iblis: std:c++17
enum class Entity : unsigned int {};
struct Component_1404F4FD0
{
    char ab0000[0x220];
    int nState;                 // 0x220
    char ab0224[0x250 - 0x224];
};
struct Registry_140524E90;
Component_1404F4FD0* sub_00000001404F4FD0(Registry_140524E90* pRegistry, Entity nEntity);   // 0x00000001404F4FD0

extern unsigned long long g_0000000141E0B608;   // 0x0000000141E0B608

struct Source_14058F360
{
    char ab0000[4];
    int nId;                    // 0x04
};

struct Event_14058F360
{
    char ab0000[0x20];
    Source_14058F360* pSource;  // 0x20
    char ab0028[8];
    unsigned long long nTime;   // 0x30
};

struct Rule_14058F360
{
    char ab0000[0x54];
    float fMaxAge;              // 0x54
    float fMinAge;              // 0x58
    char ab005C[0xB4 - 0x5C];
    int nEnabled;               // 0xB4
    int nMinAgeA;               // 0xB8
    char ab00BC[4];
    int nMinAgeB;               // 0xC0
    char ab00C4[4];
    int nAlwaysA;               // 0xC8
    int nAlwaysB;               // 0xCC
    int nMaxAgeA;               // 0xD0
    int nMaxAgeB;               // 0xD4

    bool sub_000000014058F360(const Event_14058F360* pEvent, Registry_140524E90* pRegistry, Entity nEntity);
};

// 0x000000014058F360
bool Rule_14058F360::sub_000000014058F360(const Event_14058F360* pEvent, Registry_140524E90* pRegistry, Entity nEntity)
{
    if (nEnabled == -1)
        return false;
    Component_1404F4FD0* pComponent = sub_00000001404F4FD0(pRegistry, nEntity);
    float fAge = (float)(long long)(g_0000000141E0B608 - pEvent->nTime) / 1000000000.0f;
    int nId = pEvent->pSource ? pEvent->pSource->nId : -1;
    bool bAlways = nId == nAlwaysA || nId == nAlwaysB;
    bool bState = pComponent && pComponent->nState == 3;
    bool bMin = ((nMinAgeA != -1 && nId == nMinAgeA) || (nMinAgeB != -1 && nId == nMinAgeB)) && fAge >= fMinAge;
    bool bMax = ((nMaxAgeA != -1 && nId == nMaxAgeA) || (nMaxAgeB != -1 && nId == nMaxAgeB)) && fMaxAge >= fAge;
    return bAlways || bState || bMin || bMax;
}
