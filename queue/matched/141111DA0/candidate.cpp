// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::presence::v1::FieldKey>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::presence::v1::FieldKey::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required uint32 program = 1;
    if (has_program()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->program());
    }

    // required uint32 group = 2;
    if (has_group()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->group());
    }

    // required uint32 field = 3;
    if (has_field()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field());
    }

    // optional uint64 unique_id = 4;
    if (has_unique_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->unique_id());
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

// 0x0000000141111DA0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::FieldKey>(
    const ::bgs::protocol::presence::v1::FieldKey& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::presence::v1::FieldKey::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
