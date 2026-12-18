// 0x0000000141B0C530  writes a 64-bit varint field: the tag (field number << 3, wire type 0) through 0x141B0B8E0,
// then the value through 0x141B0BA30.
// D2R-only (protobuf's WireFormatLite::WriteUInt64 shape).

struct CodedOutputStream;

void sub_0000000141B0B8E0(CodedOutputStream* pOutput, unsigned int nValue);   // 0x0000000141B0B8E0
void sub_0000000141B0BA30(CodedOutputStream* pOutput, unsigned long long nValue);   // 0x0000000141B0BA30

// 0x0000000141B0C530
void sub_0000000141B0C530(int nFieldNumber, unsigned long long nValue, CodedOutputStream* pOutput)
{
    sub_0000000141B0B8E0(pOutput, nFieldNumber << 3);
    sub_0000000141B0BA30(pOutput, nValue);
}
