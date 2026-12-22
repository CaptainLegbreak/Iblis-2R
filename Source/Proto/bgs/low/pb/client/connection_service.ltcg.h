#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::connection::v1::BoundService>(const ::bgs::protocol::connection::v1::BoundService& value);   // 0x000000014127A430
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ContentHandle>(const ::bgs::protocol::ContentHandle& value);   // 0x0000000141228320
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ProcessId>(const ::bgs::protocol::ProcessId& value);   // 0x00000001411AC8A0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ContentHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::ContentHandle* value);   // 0x0000000141228100
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ProcessId>(io::CodedInputStream* input_arg, ::bgs::protocol::ProcessId* value);   // 0x00000001411AC5C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::SemanticVersion>(io::CodedInputStream* input_arg, ::bgs::protocol::SemanticVersion* value);   // 0x00000001412795B0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::connection::v1::BoundService>(int field_number_arg, const ::bgs::protocol::connection::v1::BoundService& value, uint8* target);   // 0x000000014127A360
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ContentHandle>(int field_number_arg, const ::bgs::protocol::ContentHandle& value, uint8* target);   // 0x0000000141228220
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ProcessId>(int field_number_arg, const ::bgs::protocol::ProcessId& value, uint8* target);   // 0x00000001411AC7D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::SemanticVersion>(int field_number_arg, const ::bgs::protocol::SemanticVersion& value, uint8* target);   // 0x00000001412796D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
