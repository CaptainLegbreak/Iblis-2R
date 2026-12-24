// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::presence::v1::Field>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::FieldKey>(const ::bgs::protocol::presence::v1::FieldKey& value);   // 0x0000000141196460

}  // namespace internal
}  // namespace protobuf
}  // namespace google

__forceinline int bgs::protocol::presence::v1::Field::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const Field* default_instance = default_instance_;
    // required .bgs.protocol.presence.v1.FieldKey key = 1;
    if (has_key()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (key_ != NULL ? *key_ : *default_instance->key_));
    }

    // required .bgs.protocol.Variant value = 2;
    if (has_value()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (value_ != NULL ? *value_ : *default_instance->value_));
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411968F0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::Field>(
    const ::bgs::protocol::presence::v1::Field& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::presence::v1::Field::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
