// D2MOO's STATES_CheckStateMaskHideOnUnit: the states.txt mask at +0x2E0 of the data tables (the order of the masks puts it there).
struct D2UnitStrc;
struct D2DataTables
{
    unsigned char pad0000[0x2E0];
    const unsigned int* pHideStateMask;
};
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, const unsigned int* pMask); // 0x0000000140336440

// 0x0000000140335F10
int STATES_CheckStateMaskHideOnUnit(D2UnitStrc* pUnit)
{
    const auto* pTables = DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit));
    return STATES_CheckStateMaskOnUnit(pUnit, pTables->pHideStateMask);
}
