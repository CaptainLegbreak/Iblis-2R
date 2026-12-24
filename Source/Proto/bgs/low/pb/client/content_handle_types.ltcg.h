#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ContentHandle>(const ::bgs::protocol::ContentHandle& value);   // 0x00000001411A3AB0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ContentHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::ContentHandle* value);   // 0x00000001411A3890
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ContentHandle>(int field_number_arg, const ::bgs::protocol::ContentHandle& value, uint8* target);   // 0x00000001411A39B0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
