#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::notification::v1::Subscription>(const ::bgs::protocol::notification::v1::Subscription& value);   // 0x00000001411CD760
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::notification::v1::Target>(io::CodedInputStream* input_arg, ::bgs::protocol::notification::v1::Target* value);   // 0x00000001411CD8A0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
