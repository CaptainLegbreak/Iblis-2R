// 0x0000000140EECDF0  looks up a field of type 0x1A in a schema-described record and returns where its value lives:
// in the instance (non-negative offset from the record's variant table) or in the schema's defaults.

extern int g_0000000141D38140;   // 0x0000000141D38140

struct Field_140EECDF0
{
    int nUnknown00;     // 0x00
    int nType;          // 0x04
    int nUnknown08;     // 0x08
};

struct OffsetTable_140EECDF0
{
    long long* pOffsets;        // 0x00
    long long nUnknown08;       // 0x08
    int nVariant;               // 0x10
    int nUnknown14;             // 0x14
};

struct Default_140EECDF0
{
    char aBytes[0x40];
};

struct Schema_140EECDF0
{
    char aUnknown00[0x28];
    Field_140EECDF0* pFields;               // 0x28
    long long nFields;                      // 0x30
    unsigned int nTables;                   // 0x38
    OffsetTable_140EECDF0* pTables;         // 0x40
    long long nUnknown48;                   // 0x48
    Default_140EECDF0* pDefaults;           // 0x50
};

struct Instance_140EECDF0
{
    char aUnknown00[0x10];
    char* pData;                            // 0x10
};

struct FieldRef_140EECDF0
{
    void* pValue;
    int nUnknown08;
    int nUnknown0C;

    FieldRef_140EECDF0() : pValue(nullptr), nUnknown08(0), nUnknown0C(0) {}
    FieldRef_140EECDF0(void* pValueIn, int nA, int nB) : pValue(pValueIn), nUnknown08(nA), nUnknown0C(nB) {}
};

struct Record_140EECDF0
{
    Instance_140EECDF0* pInstance;          // 0x00
    int nUnknown08;                         // 0x08
    int nUnknown0C;                         // 0x0C
    int nUnknown10;                         // 0x10
    int nVariant;                           // 0x14
    Schema_140EECDF0* pSchema;              // 0x18

    FieldRef_140EECDF0 GetField(unsigned int nField);
};

// 0x0000000140EECDF0
FieldRef_140EECDF0 Record_140EECDF0::GetField(unsigned int nField)
{
    FieldRef_140EECDF0 tResult;
    if (nField == g_0000000141D38140)
        return tResult;
    Schema_140EECDF0* pDesc = pSchema;
    Field_140EECDF0* pField = &pDesc->pFields[nField];
    if (pField->nType != 0x1A)
        return tResult;
    long long* pOffsets = nullptr;
    for (OffsetTable_140EECDF0* pTable = pDesc->pTables; pTable != pDesc->pTables + pDesc->nTables; ++pTable)
    {
        if (pTable->nVariant == nVariant)
        {
            pOffsets = pTable->pOffsets;
            break;
        }
    }
    long long nOffset = pOffsets[nField];
    void* pValue;
    if (nOffset >= 0)
        pValue = pInstance->pData + nOffset;
    else
        pValue = &pDesc->pDefaults[(unsigned int)~nOffset];
    tResult = FieldRef_140EECDF0(pValue, nUnknown0C, pField->nUnknown00);
    return tResult;
}
