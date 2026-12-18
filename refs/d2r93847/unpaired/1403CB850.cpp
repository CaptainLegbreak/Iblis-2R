struct D2UnitStrc;
struct D2AnimSeqTxt;

struct D2AnimSeqRecordStrc
{
    const D2AnimSeqTxt* pAnimSeqTxtRecord;
};

const D2AnimSeqRecordStrc* sub_00000001403CB890(const D2UnitStrc* pUnit); // 0x00000001403CB890

// 0x00000001403CB850
const D2AnimSeqTxt* DATATBLS_GetMonSeqTxtRecordFromUnit(const D2UnitStrc* pUnit)
{
    const D2AnimSeqRecordStrc* pRecord = sub_00000001403CB890(pUnit);
    if (!pRecord)
        return nullptr;
    return pRecord->pAnimSeqTxtRecord;
}
