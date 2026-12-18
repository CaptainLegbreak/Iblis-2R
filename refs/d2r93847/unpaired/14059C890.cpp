// 0x000000014059C890  D2Game\src\Ai\AiColossal.cpp
// D2R-only (Colossal AI). Adds a unit's id to the id list at +0x1A658 of the Colossal state, then calls two
// unit setters with 1. The list's push is inlined: the value may lie inside the list itself, so it is copied
// from there when it does (a bc vector; the capacity's top bit is a flag).

struct D2UnitStrc;

struct ColossalIdList
{
    int* pData;                                        // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity;                      // +0x10

    void Reserve(unsigned long long nCapacity);        // 0x000000014059A210

    void PushBack(const int& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nSize == (this->nCapacity & 0x7FFFFFFFFFFFFFFF))
        {
            Reserve((this->nCapacity & 0x7FFFFFFFFFFFFFFF) + 1);
        }

        if (nIndex < nSize)
        {
            pData[nSize] = pData[nIndex];
        }
        else
        {
            pData[nSize] = nValue;
        }
        ++nSize;
    }
};

struct ColossalState
{
    char _unk0x00000[0x1A658];
    ColossalIdList tUnitIds;                           // +0x1A658
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_000000014034E8D0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E8D0
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010

// 0x000000014059C890
void sub_000000014059C890_AddUnit(ColossalState* pState, D2UnitStrc* pUnit)
{
    ColossalIdList* pUnitIds = &pState->tUnitIds;
#line 526 "D2Game\\src\\Ai\\AiColossal.cpp"
    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    pUnitIds->PushBack(nUnitId);
    sub_000000014034E8D0(pUnit, 1);
    sub_000000014034F010(pUnit, 1);
}
