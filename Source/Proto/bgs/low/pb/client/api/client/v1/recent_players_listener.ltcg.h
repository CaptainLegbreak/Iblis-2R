#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::recent_players::v1::client::RecentPlayer>(const ::bgs::protocol::recent_players::v1::client::RecentPlayer& value);   // 0x0000000141157A40
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::recent_players::v1::client::RecentPlayer>(io::CodedInputStream* input_arg, ::bgs::protocol::recent_players::v1::client::RecentPlayer* value);   // 0x00000001411577B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment* value);   // 0x00000001406ACD30
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::recent_players::v1::client::RecentPlayer>(int field_number_arg, const ::bgs::protocol::recent_players::v1::client::RecentPlayer& value, uint8* target);   // 0x00000001411578D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
