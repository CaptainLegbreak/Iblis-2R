#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::Attribute>(const ::bgs::protocol::Attribute& value);   // 0x0000000141115460
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EntityId>(const ::bgs::protocol::EntityId& value);   // 0x000000014110AD10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::Attribute>(io::CodedInputStream* input_arg, ::bgs::protocol::Attribute* value);   // 0x0000000141115240
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::EntityId>(io::CodedInputStream* input_arg, ::bgs::protocol::EntityId* value);   // 0x000000014110A390
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::Attribute>(int field_number_arg, const ::bgs::protocol::Attribute& value, uint8* target);   // 0x0000000141115360
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(int field_number_arg, const ::bgs::protocol::EntityId& value, uint8* target);   // 0x000000014110AA20

}  // namespace internal
}  // namespace protobuf
}  // namespace google
