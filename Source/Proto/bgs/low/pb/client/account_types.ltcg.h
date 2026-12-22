#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountId>(const ::bgs::protocol::account::v1::AccountId& value);   // 0x000000014118E530
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountLicense>(const ::bgs::protocol::account::v1::AccountLicense& value);   // 0x000000014118FC60
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::CAIS>(const ::bgs::protocol::account::v1::CAIS& value);   // 0x00000001411906D0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EntityId>(const ::bgs::protocol::EntityId& value);   // 0x000000014118F2C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x000000014118E1C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameSessionLocation>(const ::bgs::protocol::account::v1::GameSessionLocation& value);   // 0x0000000141190260
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::IgrId>(const ::bgs::protocol::account::v1::IgrId& value);   // 0x00000001411903C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountFieldOptions>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountFieldOptions* value);   // 0x000000014118EB50
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountFieldTags>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountFieldTags* value);   // 0x000000014118EC70
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountId* value);   // 0x000000014118E2B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountLicense>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountLicense* value);   // 0x000000014118F770
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountState>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountState* value);   // 0x0000000141191190
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::EntityId>(io::CodedInputStream* input_arg, ::bgs::protocol::EntityId* value);   // 0x000000014118E940
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountFieldOptions>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountFieldOptions* value);   // 0x000000014118ED90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountFieldTags>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountFieldTags* value);   // 0x000000014118EEB0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x000000014118DE90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountList>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountList* value);   // 0x0000000141190A30
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountState>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountState* value);   // 0x0000000141191500
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountId>(int field_number_arg, const ::bgs::protocol::account::v1::AccountId& value, uint8* target);   // 0x000000014118E480
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountLicense>(int field_number_arg, const ::bgs::protocol::account::v1::AccountLicense& value, uint8* target);   // 0x000000014118FB90
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::CAIS>(int field_number_arg, const ::bgs::protocol::account::v1::CAIS& value, uint8* target);   // 0x00000001411905F0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(int field_number_arg, const ::bgs::protocol::EntityId& value, uint8* target);   // 0x000000014118EFD0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountFieldOptions>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountFieldOptions& value, uint8* target);   // 0x000000014118F090
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountFieldTags>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountFieldTags& value, uint8* target);   // 0x000000014118F1C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x000000014118E0E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::RestrictionStatus>(int field_number_arg, const ::bgs::protocol::account::v1::RestrictionStatus& value, uint8* target);   // 0x0000000141191740

}  // namespace internal
}  // namespace protobuf
}  // namespace google
