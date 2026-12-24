#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::v2::Attribute>(const ::bgs::protocol::v2::Attribute& value);   // 0x0000000141128600
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::v2::Variant>(const ::bgs::protocol::v2::Variant& value);   // 0x00000001411404C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Attribute>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Attribute* value);   // 0x00000001411282F0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Variant>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Variant* value);   // 0x0000000141140280
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::v2::Attribute>(int field_number_arg, const ::bgs::protocol::v2::Attribute& value, uint8* target);   // 0x0000000141128520
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::v2::Variant>(int field_number_arg, const ::bgs::protocol::v2::Variant& value, uint8* target);   // 0x00000001411403A0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
