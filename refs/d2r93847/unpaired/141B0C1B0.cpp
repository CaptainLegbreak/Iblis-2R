// 0x0000000141B0C1B0  writes a varint field: the tag (field number << 3, wire type 0) then the value, both
// through 0x141B0B8E0
// D2R-only (protobuf's WireFormatLite::WriteBool shape).

struct CodedOutputStream;

void sub_0000000141B0B8E0(CodedOutputStream* pOutput, unsigned int nValue);   // 0x0000000141B0B8E0

// 0x0000000141B0C1B0
void sub_0000000141B0C1B0(int nFieldNumber, bool bValue, CodedOutputStream* pOutput)
{
    sub_0000000141B0B8E0(pOutput, nFieldNumber << 3);
    sub_0000000141B0B8E0(pOutput, bValue);
}
