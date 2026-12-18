// 0x0000000141B0C410  writes a fixed32 field: the tag (field number << 3, wire type 5) through 0x141B0B8E0, then
// the value through 0x141B0B6B0.
// D2R-only (protobuf's WireFormatLite::WriteFixed32 shape).

struct CodedOutputStream;

void sub_0000000141B0B8E0(CodedOutputStream* pOutput, unsigned int nValue);   // 0x0000000141B0B8E0
void sub_0000000141B0B6B0(CodedOutputStream* pOutput, unsigned int nValue);   // 0x0000000141B0B6B0

// 0x0000000141B0C410
void sub_0000000141B0C410(int nFieldNumber, unsigned int nValue, CodedOutputStream* pOutput)
{
    sub_0000000141B0B8E0(pOutput, (nFieldNumber << 3) | 5);
    sub_0000000141B0B6B0(pOutput, nValue);
}
