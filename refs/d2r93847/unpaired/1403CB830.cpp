struct D2UnitStrc;
struct D2AnimSeqTxt;

struct D2AnimSeqRecordStrc
{
    const D2AnimSeqTxt* pAnimSeqTxtRecord;
    unsigned int nSeqFramesCount;
};

const D2AnimSeqRecordStrc* sub_00000001403CB890(const D2UnitStrc* pUnit); // 0x00000001403CB890

// 0x00000001403CB830
unsigned int DATATBLS_GetSeqFramePointsCount(const D2UnitStrc* pUnit)
{
    const D2AnimSeqRecordStrc* pRecord = sub_00000001403CB890(pUnit);
    if (!pRecord)
        return 0;
    return pRecord->nSeqFramesCount << 8;
}
