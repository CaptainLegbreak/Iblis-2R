#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountId>(const ::bgs::protocol::account::v1::AccountId& value);   // 0x00000001406A88E0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountLicense>(const ::bgs::protocol::account::v1::AccountLicense& value);   // 0x000000014110B6B0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::CAIS>(const ::bgs::protocol::account::v1::CAIS& value);   // 0x000000014110C120
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EntityId>(const ::bgs::protocol::EntityId& value);   // 0x000000014110AD10
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x0000000141109CA0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameSessionLocation>(const ::bgs::protocol::account::v1::GameSessionLocation& value);   // 0x000000014110BCB0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::IgrId>(const ::bgs::protocol::account::v1::IgrId& value);   // 0x000000014110BE10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountFieldOptions>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountFieldOptions* value);   // 0x000000014110A5A0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountFieldTags>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountFieldTags* value);   // 0x000000014110A6C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountId* value);   // 0x0000000141109D90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountLicense>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountLicense* value);   // 0x000000014110B1C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountState>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountState* value);   // 0x000000014110CBE0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::EntityId>(io::CodedInputStream* input_arg, ::bgs::protocol::EntityId* value);   // 0x000000014110A390
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountFieldOptions>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountFieldOptions* value);   // 0x000000014110A7E0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountFieldTags>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountFieldTags* value);   // 0x000000014110A900
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x0000000141109970
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountList>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountList* value);   // 0x000000014110C480
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountState>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountState* value);   // 0x000000014110CF50
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountId>(int field_number_arg, const ::bgs::protocol::account::v1::AccountId& value, uint8* target);   // 0x0000000141109F60
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountLicense>(int field_number_arg, const ::bgs::protocol::account::v1::AccountLicense& value, uint8* target);   // 0x000000014110B5E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::CAIS>(int field_number_arg, const ::bgs::protocol::account::v1::CAIS& value, uint8* target);   // 0x000000014110C040
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(int field_number_arg, const ::bgs::protocol::EntityId& value, uint8* target);   // 0x000000014110AA20
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountFieldOptions>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountFieldOptions& value, uint8* target);   // 0x000000014110AAE0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountFieldTags>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountFieldTags& value, uint8* target);   // 0x000000014110AC10
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x0000000141109BC0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::RestrictionStatus>(int field_number_arg, const ::bgs::protocol::account::v1::RestrictionStatus& value, uint8* target);   // 0x000000014110D190

}  // namespace internal
}  // namespace protobuf
}  // namespace google
