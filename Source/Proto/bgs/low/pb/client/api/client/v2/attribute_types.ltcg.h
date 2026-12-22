#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::v2::Attribute>(const ::bgs::protocol::v2::Attribute& value);   // 0x00000001411ACCC0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::v2::Variant>(const ::bgs::protocol::v2::Variant& value);   // 0x00000001411C4C20
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Attribute>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Attribute* value);   // 0x00000001411AC9B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Variant>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Variant* value);   // 0x00000001411C49E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::v2::Attribute>(int field_number_arg, const ::bgs::protocol::v2::Attribute& value, uint8* target);   // 0x00000001411ACBE0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::v2::Variant>(int field_number_arg, const ::bgs::protocol::v2::Variant& value, uint8* target);   // 0x00000001411C4B00

}  // namespace internal
}  // namespace protobuf
}  // namespace google
