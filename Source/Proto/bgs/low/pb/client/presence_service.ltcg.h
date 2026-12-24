#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EntityId>(const ::bgs::protocol::EntityId& value);   // 0x000000014110AD10
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::Field>(const ::bgs::protocol::presence::v1::Field& value);   // 0x0000000141112230
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::FieldKey>(const ::bgs::protocol::presence::v1::FieldKey& value);   // 0x0000000141111DA0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::FieldOperation>(const ::bgs::protocol::presence::v1::FieldOperation& value);   // 0x0000000141112540
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::EntityId>(io::CodedInputStream* input_arg, ::bgs::protocol::EntityId* value);   // 0x000000014110A390
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::Field>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::Field* value);   // 0x0000000141111F10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::FieldKey>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::FieldKey* value);   // 0x0000000141111A60
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::FieldOperation>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::FieldOperation* value);   // 0x0000000141112360
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::presence::v1::SubscribeResult>(io::CodedInputStream* input_arg, ::bgs::protocol::presence::v1::SubscribeResult* value);   // 0x000000014119E680
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(int field_number_arg, const ::bgs::protocol::EntityId& value, uint8* target);   // 0x000000014110AA20
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::presence::v1::Field>(int field_number_arg, const ::bgs::protocol::presence::v1::Field& value, uint8* target);   // 0x0000000141112120
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::presence::v1::FieldKey>(int field_number_arg, const ::bgs::protocol::presence::v1::FieldKey& value, uint8* target);   // 0x0000000141111CA0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
