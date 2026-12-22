#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x000000014118E1C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::Identity>(const ::bgs::protocol::account::v1::Identity& value);   // 0x00000001411C25D0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x000000014118DE90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::Identity>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::Identity* value);   // 0x00000001411C22D0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::session::v1::SessionState>(io::CodedInputStream* input_arg, ::bgs::protocol::session::v1::SessionState* value);   // 0x00000001411C26B0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x000000014118E0E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::Identity>(int field_number_arg, const ::bgs::protocol::account::v1::Identity& value, uint8* target);   // 0x00000001411C24E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::session::v1::SessionOptions>(int field_number_arg, const ::bgs::protocol::session::v1::SessionOptions& value, uint8* target);   // 0x00000001411AE110

}  // namespace internal
}  // namespace protobuf
}  // namespace google
