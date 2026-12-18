struct D2UnitStrc;
struct D2DataTablesStrc
{
    unsigned char pad0000[0x2F0];
    const unsigned int* pTransformStateMask;
};
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, const unsigned int* pMask); // 0x0000000140336440

// 0x0000000140335EB0
int STATES_CheckStateMaskTransformOnUnit(D2UnitStrc* pUnit)
{
    const auto* pTables = DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit));
    return STATES_CheckStateMaskOnUnit(pUnit, pTables->pTransformStateMask);
}
