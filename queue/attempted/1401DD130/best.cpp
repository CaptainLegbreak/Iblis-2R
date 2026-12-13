struct Data_1401DD130
{
    unsigned short nUnused00;   // 0x00
    unsigned short nClass;      // 0x02
    char pad04[0xC];            // 0x04
    int nId;                    // 0x10
};

struct Unit_1401DD130
{
    int nType;                  // 0x00
    char pad04[0x34];           // 0x04
    Data_1401DD130* pData;      // 0x38
};

struct Ref_1401DD130
{
    int nValue;                 // 0x00
    int nExtra;                 // 0x04

    explicit Ref_1401DD130(int nNewValue) : nValue(nNewValue), nExtra(0) {}
};

class Resolver_1401DD130
{
public:
    Ref_1401DD130 sub_00000001401DD130(const Unit_1401DD130* pUnit);
};

// Returns the unit's id for missiles, items and tiles, else its class.
// 0x00000001401DD130
Ref_1401DD130 Resolver_1401DD130::sub_00000001401DD130(const Unit_1401DD130* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return Ref_1401DD130(pUnit->pData->nId);
    }
    return Ref_1401DD130(pUnit->pData ? pUnit->pData->nClass : 0);
}
