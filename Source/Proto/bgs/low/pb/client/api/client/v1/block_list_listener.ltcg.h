#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(const ::bgs::protocol::block_list::v1::client::BlockedPlayer& value);   // 0x00000001411A69E0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(io::CodedInputStream* input_arg, ::bgs::protocol::block_list::v1::client::BlockedPlayer* value);   // 0x00000001411A67B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment* value);   // 0x00000001406ACD30
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(int field_number_arg, const ::bgs::protocol::block_list::v1::client::BlockedPlayer& value, uint8* target);   // 0x00000001411A68D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
