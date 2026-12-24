#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ProcessId>(const ::bgs::protocol::ProcessId& value);   // 0x00000001411281E0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ObjectAddress>(io::CodedInputStream* input_arg, ::bgs::protocol::ObjectAddress* value);   // 0x00000001411EB730
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ProcessId>(io::CodedInputStream* input_arg, ::bgs::protocol::ProcessId* value);   // 0x0000000141127F00
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ProcessId>(int field_number_arg, const ::bgs::protocol::ProcessId& value, uint8* target);   // 0x0000000141128110

}  // namespace internal
}  // namespace protobuf
}  // namespace google
