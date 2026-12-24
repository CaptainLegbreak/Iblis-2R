// bgs::protocol::notification::v1::Target::mutable_identity, as protoc wrote it in notification_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_Target_identity
#include "bgs/low/pb/client/notification_types.pb.h"
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static TargetIdentity* TargetIdentity_default_instance_;   // 0x0000000141E10150
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v1::TargetIdentity::SharedCtor() {
  _cached_size_ = 0;
  account_ = NULL;
  game_account_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v1::TargetIdentity::TargetIdentity()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v1.TargetIdentity)
}

IBLIS_SHDTOR void bgs::protocol::notification::v1::TargetIdentity::SharedDtor() {
  if (this != TargetIdentity_default_instance_) {
    delete account_;
    delete game_account_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v1::TargetIdentity::~TargetIdentity() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v1.TargetIdentity)
  SharedDtor();
}

// 0x000000014111E820
::bgs::protocol::notification::v1::TargetIdentity* bgs::protocol::notification::v1::Target::mutable_identity() {
  set_has_identity();
  if (identity_ == NULL) identity_ = new ::bgs::protocol::notification::v1::TargetIdentity;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.notification.v1.Target.identity)
  return identity_;
}
