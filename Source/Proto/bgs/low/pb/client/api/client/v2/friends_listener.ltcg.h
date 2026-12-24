#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::Friend>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::Friend* value);   // 0x00000001411BF320
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::ReceivedInvitation>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::ReceivedInvitation* value);   // 0x00000001411BF000
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::RemovedFriendAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::RemovedFriendAssignment* value);   // 0x00000001406ACD30
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::friends::v2::client::SentInvitation>(io::CodedInputStream* input_arg, ::bgs::protocol::friends::v2::client::SentInvitation* value);   // 0x00000001411BED70
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::friends::v2::client::Friend>(int field_number_arg, const ::bgs::protocol::friends::v2::client::Friend& value, uint8* target);   // 0x00000001411BF440
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::friends::v2::client::SentInvitation>(int field_number_arg, const ::bgs::protocol::friends::v2::client::SentInvitation& value, uint8* target);   // 0x00000001411BEE90

}  // namespace internal
}  // namespace protobuf
}  // namespace google
