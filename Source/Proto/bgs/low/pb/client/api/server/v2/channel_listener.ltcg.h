#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::ChannelId>(const ::bgs::protocol::channel::v2::ChannelId& value);   // 0x00000001411ADC60
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x000000014118E1C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelId>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelId* value);   // 0x00000001411AD4B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x000000014118DE90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::Member>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::Member* value);   // 0x00000001411AD700
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::MemberStateAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::MemberStateAssignment* value);   // 0x00000001411F7A60
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::RoleAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::RoleAssignment* value);   // 0x00000001411F7E80
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelId>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelId& value, uint8* target);   // 0x00000001411ADA60
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x000000014118E0E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::RoleAssignment>(int field_number_arg, const ::bgs::protocol::channel::v2::RoleAssignment& value, uint8* target);   // 0x00000001411F80B0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
