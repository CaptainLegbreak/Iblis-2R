#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::ChannelId>(const ::bgs::protocol::channel::v2::ChannelId& value);   // 0x00000001411295A0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x0000000141109CA0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelId>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelId* value);   // 0x0000000141128DF0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x0000000141109970
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::Member>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::Member* value);   // 0x0000000141129040
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::MemberStateAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::MemberStateAssignment* value);   // 0x0000000141173220
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::RoleAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::RoleAssignment* value);   // 0x0000000141173640
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelId>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelId& value, uint8* target);   // 0x00000001411293A0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x0000000141109BC0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::RoleAssignment>(int field_number_arg, const ::bgs::protocol::channel::v2::RoleAssignment& value, uint8* target);   // 0x0000000141173870

}  // namespace internal
}  // namespace protobuf
}  // namespace google
