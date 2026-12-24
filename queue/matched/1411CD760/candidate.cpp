// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::notification::v1::Subscription>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/notification_types.ltcg.h"

__forceinline int bgs::protocol::notification::v1::Subscription::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional .bgs.protocol.account.v1.Identity subscriber = 2;
    if (has_subscriber()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->subscriber());
    }

    // optional bool delivery_required = 3 [deprecated = true];
    if (has_delivery_required()) {
      total_size += 1 + 1;
    }

  }
  // repeated .bgs.protocol.notification.v1.Target target = 1;
  total_size += 1 * this->target_size();
  for (int i = 0; i < this->target_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->target(i));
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

// 0x00000001411CD760
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::notification::v1::Subscription>(
    const ::bgs::protocol::notification::v1::Subscription& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::notification::v1::Subscription::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
