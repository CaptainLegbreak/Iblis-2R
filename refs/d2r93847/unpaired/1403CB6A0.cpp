struct D2UnitStrc;
struct D2AnimSeqTxt;

struct D2AnimSeqRecordStrc
{
    const D2AnimSeqTxt* pAnimSeqTxtRecord;
    unsigned int nSeqFramesCount;
    unsigned int nFramesCount;
    unsigned int nValue;
};

const D2AnimSeqRecordStrc* sub_00000001403CB890(const D2UnitStrc* pUnit); // 0x00000001403CB890

// 0x00000001403CB6A0
unsigned int DATATBLS_GetSequenceValueOrDefault(const D2UnitStrc* pUnit)
{
    if (const D2AnimSeqRecordStrc* pRecord = sub_00000001403CB890(pUnit))
    {
        if (const unsigned int nValue = pRecord->nValue)
            return nValue;
    }
    return 256;
}
