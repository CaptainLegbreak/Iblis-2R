// bgs::protocol::notification::v1::Subscription::SerializeWithCachedSizesToArray, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::Identity>(int field_number_arg, const ::bgs::protocol::account::v1::Identity& value, uint8* target);   // 0x00000001411C24E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::notification::v1::Target>(int field_number_arg, const ::bgs::protocol::notification::v1::Target& value, uint8* target);   // 0x0000000141252360

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001412546D0
::google::protobuf::uint8* bgs::protocol::notification::v1::Subscription::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.notification.v1.Subscription)
  // repeated .bgs.protocol.notification.v1.Target target = 1;
  for (int i = 0; i < this->target_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->target(i), target);
  }

  // optional .bgs.protocol.account.v1.Identity subscriber = 2;
  if (has_subscriber()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->subscriber(), target);
  }

  // optional bool delivery_required = 3 [deprecated = true];
  if (has_delivery_required()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->delivery_required(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.notification.v1.Subscription)
  return target;
}
