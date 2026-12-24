// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::v2::Attribute>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/attribute_types.ltcg.h"

__forceinline int bgs::protocol::v2::Attribute::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string name = 1;
    if (has_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->name());
    }

    // optional .bgs.protocol.v2.Variant value = 2;
    if (has_value()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->value());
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

// 0x00000001411ACCC0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::v2::Attribute>(
    const ::bgs::protocol::v2::Attribute& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::v2::Attribute::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
