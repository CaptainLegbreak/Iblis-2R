#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ProcessId>(const ::bgs::protocol::ProcessId& value);   // 0x00000001411AC8A0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ObjectAddress>(io::CodedInputStream* input_arg, ::bgs::protocol::ObjectAddress* value);   // 0x00000001412700D0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ProcessId>(io::CodedInputStream* input_arg, ::bgs::protocol::ProcessId* value);   // 0x00000001411AC5C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ProcessId>(int field_number_arg, const ::bgs::protocol::ProcessId& value, uint8* target);   // 0x00000001411AC7D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
