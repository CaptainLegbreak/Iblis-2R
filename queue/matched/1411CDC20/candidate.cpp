// bgs::protocol::notification::v1::Notification::mutable_forwarding_identity, as protoc wrote it in notification_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_Notification_forwarding_identity
#include "bgs/low/pb/client/notification_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::Identity::SharedCtor() {
  _cached_size_ = 0;
  account_ = NULL;
  game_account_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::Identity::Identity()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.Identity)
}

// 0x00000001411CDC20
::bgs::protocol::account::v1::Identity* bgs::protocol::notification::v1::Notification::mutable_forwarding_identity() {
  set_has_forwarding_identity();
  if (forwarding_identity_ == NULL) forwarding_identity_ = new ::bgs::protocol::account::v1::Identity;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.notification.v1.Notification.forwarding_identity)
  return forwarding_identity_;
}
