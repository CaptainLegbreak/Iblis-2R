#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x0000000141109CA0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::Identity>(const ::bgs::protocol::account::v1::Identity& value);   // 0x000000014113DF10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x0000000141109970
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::Identity>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::Identity* value);   // 0x000000014113DC10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::session::v1::SessionState>(io::CodedInputStream* input_arg, ::bgs::protocol::session::v1::SessionState* value);   // 0x000000014113DFF0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x0000000141109BC0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::Identity>(int field_number_arg, const ::bgs::protocol::account::v1::Identity& value, uint8* target);   // 0x000000014113DE20
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::session::v1::SessionOptions>(int field_number_arg, const ::bgs::protocol::session::v1::SessionOptions& value, uint8* target);   // 0x0000000141129A50

}  // namespace internal
}  // namespace protobuf
}  // namespace google
