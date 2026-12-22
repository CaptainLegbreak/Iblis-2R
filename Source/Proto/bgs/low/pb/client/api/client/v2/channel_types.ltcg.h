#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountId>(const ::bgs::protocol::account::v1::AccountId& value);   // 0x000000014118E530
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::v2::Attribute>(const ::bgs::protocol::v2::Attribute& value);   // 0x00000001411ACCC0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::ChannelId>(const ::bgs::protocol::channel::v2::ChannelId& value);   // 0x00000001411ADC60
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::CreateMemberOptions>(const ::bgs::protocol::channel::v2::CreateMemberOptions& value);   // 0x00000001411AD3C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x000000014118E1C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::MemberDescription>(const ::bgs::protocol::channel::v2::MemberDescription& value);   // 0x00000001411AE4A0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ProcessId>(const ::bgs::protocol::ProcessId& value);   // 0x00000001411AC8A0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::PublicChannelState>(const ::bgs::protocol::channel::v2::PublicChannelState& value);   // 0x00000001411ADD70
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::UniqueChannelType>(const ::bgs::protocol::channel::v2::UniqueChannelType& value);   // 0x00000001411AD2E0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountId* value);   // 0x000000014118E2B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::v2::Attribute>(io::CodedInputStream* input_arg, ::bgs::protocol::v2::Attribute* value);   // 0x00000001411AC9B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelDescription>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelDescription* value);   // 0x00000001411ADED0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelId>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelId* value);   // 0x00000001411AD4B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelInvitation>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelInvitation* value);   // 0x00000001411AD820
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::ChannelSlot>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::ChannelSlot* value);   // 0x00000001411ADFF0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::CreateMemberOptions>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::CreateMemberOptions* value);   // 0x00000001411ACEE0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x000000014118DE90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::Member>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::Member* value);   // 0x00000001411AD700
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::MemberDescription>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::MemberDescription* value);   // 0x00000001411AE280
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::ProcessId>(io::CodedInputStream* input_arg, ::bgs::protocol::ProcessId* value);   // 0x00000001411AC5C0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::channel::v2::UniqueChannelType>(io::CodedInputStream* input_arg, ::bgs::protocol::channel::v2::UniqueChannelType* value);   // 0x00000001411ACDC0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountId>(int field_number_arg, const ::bgs::protocol::account::v1::AccountId& value, uint8* target);   // 0x000000014118E480
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::v2::Attribute>(int field_number_arg, const ::bgs::protocol::v2::Attribute& value, uint8* target);   // 0x00000001411ACBE0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelId>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelId& value, uint8* target);   // 0x00000001411ADA60
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelSlot>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelSlot& value, uint8* target);   // 0x00000001411AE110
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::CreateMemberOptions>(int field_number_arg, const ::bgs::protocol::channel::v2::CreateMemberOptions& value, uint8* target);   // 0x00000001411AD1D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x000000014118E0E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::MemberDescription>(int field_number_arg, const ::bgs::protocol::channel::v2::MemberDescription& value, uint8* target);   // 0x00000001411AE3A0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ProcessId>(int field_number_arg, const ::bgs::protocol::ProcessId& value, uint8* target);   // 0x00000001411AC7D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::UniqueChannelType>(int field_number_arg, const ::bgs::protocol::channel::v2::UniqueChannelType& value, uint8* target);   // 0x00000001411AD100

}  // namespace internal
}  // namespace protobuf
}  // namespace google
