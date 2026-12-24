#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EntityId>(const ::bgs::protocol::EntityId& value);   // 0x000000014110AD10
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::authentication::v1::VersionInfo>(const ::bgs::protocol::authentication::v1::VersionInfo& value);   // 0x000000014114AEA0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::EntityId>(io::CodedInputStream* input_arg, ::bgs::protocol::EntityId* value);   // 0x000000014110A390
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(int field_number_arg, const ::bgs::protocol::EntityId& value, uint8* target);   // 0x000000014110AA20

}  // namespace internal
}  // namespace protobuf
}  // namespace google
