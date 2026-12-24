struct Data_14019A700
{
    unsigned short nUnused00;   // 0x00
    unsigned short nClass;      // 0x02
    char pad04[0xC];            // 0x04
    int nId;                    // 0x10
};

struct Unit_14019A700
{
    int nType;                  // 0x00
    char pad04[0x34];           // 0x04
    Data_14019A700* pData;      // 0x38
};

struct Ref_14019A700
{
    int nValue;                 // 0x00
    int nExtra;                 // 0x04

    explicit Ref_14019A700(int nNewValue) : nValue(nNewValue), nExtra(0) {}
};

class Resolver_14019A700
{
public:
    Ref_14019A700 sub_000000014019A700(const Unit_14019A700* pUnit);
};

// Returns the unit's id for missiles, items and tiles, else its class.
// 0x000000014019A700
Ref_14019A700 Resolver_14019A700::sub_000000014019A700(const Unit_14019A700* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return Ref_14019A700(pUnit->pData->nId);
    }
    return Ref_14019A700(pUnit->pData ? pUnit->pData->nClass : 0);
}
