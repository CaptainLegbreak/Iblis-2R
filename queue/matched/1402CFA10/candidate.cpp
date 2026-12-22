// iblis: std:c++17
typedef unsigned char uint8_t;

struct Record_1400F94C0;
struct StatList;
struct StatRecord;
struct Unit;
int sub_00000001402CD180(Unit *, int, int);   // 0x00000001402CD180
StatList* sub_00000001402CD720(Unit* owner, Unit* fallback, int state, int flags);   // 0x00000001402CD720
Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList *, int, StatRecord *);   // 0x0000000140250EA0
void sub_0000000140254130(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x0000000140254130

struct Property_1402CFA10
{
    int nProperty;                          // 0x00
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

// Same shape as 0x1402CF940 for stat 0x53 (class skills): the layer is the class that the old per-class skill stat
// names (0x53 to 0x57, 0xB3, 0xB4 for classes 0 to 6).
// 0x00000001402CFA10
long long sub_00000001402CFA10(uint8_t nVersion, long long nType, void* pUnit, void* pItem, Property_1402CFA10* pProperty, int nStat, int bUseBase, int nState, int nFlags)
{
    int nValue = sub_00000001402CD180((Unit *)pItem, pProperty->nMin, pProperty->nMax);
    if (nValue != 0)
    {
        StatList* pStatList = sub_00000001402CD720((Unit *)pUnit, (Unit *)pItem, nState, nFlags);
        if (pStatList != nullptr)
        {
            int nClass = 0;
            switch (nStat)
            {
            case 0x53:
                nClass = 0;
                break;
            case 0x54:
                nClass = 1;
                break;
            case 0x55:
                nClass = 2;
                break;
            case 0x56:
                nClass = 3;
                break;
            case 0x57:
                nClass = 4;
                break;
            case 0xB3:
                nClass = 5;
                break;
            case 0xB4:
                nClass = 6;
                break;
            }
            if (bUseBase != 0)
            {
                Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, 0x53);
                if (pRecord == nullptr)
                    nValue = 0;
                else
                    nValue = BaseStat(pStatList, 0x530000 + nClass, (StatRecord *)pRecord);
                nValue = -nValue;
            }
            sub_0000000140254130(nVersion, pStatList, 0x53, nValue, nClass);
            return 1;
        }
    }
    return 0;
}
