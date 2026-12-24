#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::v2::Attribute>(const ::bgs::protocol::v2::Attribute& value);   // 0x0000000141128600
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::friends::v2::client::UserDescription>(const ::bgs::protocol::friends::v2::client::UserDescription& value);   // 0x0000000141154130
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Attribute>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Attribute* value);   // 0x00000001411282F0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::v2::Attribute>(int field_number_arg, const ::bgs::protocol::v2::Attribute& value, uint8* target);   // 0x0000000141128520

}  // namespace internal
}  // namespace protobuf
}  // namespace google
