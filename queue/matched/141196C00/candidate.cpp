// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::presence::v1::FieldOperation>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/presence_types.ltcg.h"

__forceinline int bgs::protocol::presence::v1::FieldOperation::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required .bgs.protocol.presence.v1.Field field = 1;
    if (has_field()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field());
    }

    // optional .bgs.protocol.presence.v1.FieldOperation.OperationType operation = 2 [default = SET];
    if (has_operation()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->operation());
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

// 0x0000000141196C00
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::presence::v1::FieldOperation>(
    const ::bgs::protocol::presence::v1::FieldOperation& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::presence::v1::FieldOperation::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
