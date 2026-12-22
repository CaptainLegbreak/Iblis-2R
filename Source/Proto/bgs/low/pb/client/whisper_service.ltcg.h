#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountId>(const ::bgs::protocol::account::v1::AccountId& value);   // 0x000000014118E530
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountId>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::AccountId* value);   // 0x000000014118E2B0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::whisper::v1::Whisper>(io::CodedInputStream* input_arg, ::bgs::protocol::whisper::v1::Whisper* value);   // 0x0000000141202340
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountId>(int field_number_arg, const ::bgs::protocol::account::v1::AccountId& value, uint8* target);   // 0x000000014118E480

}  // namespace internal
}  // namespace protobuf
}  // namespace google
