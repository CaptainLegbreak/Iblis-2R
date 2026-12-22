#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(const ::bgs::protocol::block_list::v1::client::BlockedPlayer& value);   // 0x000000014122B250
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(io::CodedInputStream* input_arg, ::bgs::protocol::block_list::v1::client::BlockedPlayer* value);   // 0x000000014122B020
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment>(io::CodedInputStream* input_arg, ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment* value);   // 0x000000014071CA30
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(int field_number_arg, const ::bgs::protocol::block_list::v1::client::BlockedPlayer& value, uint8* target);   // 0x000000014122B140

}  // namespace internal
}  // namespace protobuf
}  // namespace google
