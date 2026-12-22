#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ContentHandle>(const ::bgs::protocol::ContentHandle& value);   // 0x0000000141228320
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ContentHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::ContentHandle* value);   // 0x0000000141228100
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ContentHandle>(int field_number_arg, const ::bgs::protocol::ContentHandle& value, uint8* target);   // 0x0000000141228220

}  // namespace internal
}  // namespace protobuf
}  // namespace google
