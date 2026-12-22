#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::Friend>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::Friend* value);   // 0x0000000141243CC0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::ReceivedInvitation>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::ReceivedInvitation* value);   // 0x00000001412439A0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::RemovedFriendAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::RemovedFriendAssignment* value);   // 0x000000014071CA30
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::SentInvitation>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::SentInvitation* value);   // 0x0000000141243710
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::friends::v2::client::Friend>(int field_number_arg, const ::bgs::protocol::friends::v2::client::Friend& value, uint8* target);   // 0x0000000141243DE0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::friends::v2::client::SentInvitation>(int field_number_arg, const ::bgs::protocol::friends::v2::client::SentInvitation& value, uint8* target);   // 0x0000000141243830

}  // namespace internal
}  // namespace protobuf
}  // namespace google
