#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EntityId>(const ::bgs::protocol::EntityId& value);   // 0x000000014118F2C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::Field>(const ::bgs::protocol::presence::v1::Field& value);   // 0x00000001411968F0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::FieldKey>(const ::bgs::protocol::presence::v1::FieldKey& value);   // 0x0000000141196460
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::FieldOperation>(const ::bgs::protocol::presence::v1::FieldOperation& value);   // 0x0000000141196C00
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::EntityId>(io::CodedInputStream* input_arg, ::bgs::protocol::EntityId* value);   // 0x000000014118E940
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::Field>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::Field* value);   // 0x00000001411965D0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::FieldKey>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::FieldKey* value);   // 0x0000000141196120
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::FieldOperation>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::FieldOperation* value);   // 0x0000000141196A20
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::SubscribeResult>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::SubscribeResult* value);   // 0x0000000141222EF0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(int field_number_arg, const ::bgs::protocol::EntityId& value, uint8* target);   // 0x000000014118EFD0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::presence::v1::Field>(int field_number_arg, const ::bgs::protocol::presence::v1::Field& value, uint8* target);   // 0x00000001411967E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::presence::v1::FieldKey>(int field_number_arg, const ::bgs::protocol::presence::v1::FieldKey& value, uint8* target);   // 0x0000000141196360

}  // namespace internal
}  // namespace protobuf
}  // namespace google
