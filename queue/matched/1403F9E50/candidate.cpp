// Clears the byte at +0x3B and the unaligned 32-bit value at +0x3F of a packed record, returning the record.

#pragma pack(push, 1)
struct sub_00000001403F9E50_Record
{
    char unk0x00[0x3B];
    unsigned char nFlag;            // +0x3B
    char unk0x3C[0x3];
    int nValue;                     // +0x3F
};
#pragma pack(pop)

// 0x00000001403F9E50
sub_00000001403F9E50_Record* sub_00000001403F9E50(sub_00000001403F9E50_Record* pRecord)
{
    pRecord->nFlag = 0;
    pRecord->nValue = 0;
    return pRecord;
}
