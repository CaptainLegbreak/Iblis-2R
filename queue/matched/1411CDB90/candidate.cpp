// bgs::protocol::notification::v1::Notification::mutable_sender_account_id, as protoc wrote it in notification_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_Notification_sender_account_id
#include "bgs/low/pb/client/notification_types.pb.h"
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::EntityId::SharedCtor() {
  _cached_size_ = 0;
  high_ = GOOGLE_ULONGLONG(0);
  low_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::EntityId::EntityId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.EntityId)
}

IBLIS_SHDTOR void bgs::protocol::EntityId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EntityId::~EntityId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EntityId)
  SharedDtor();
}

// 0x00000001411CDB90
::bgs::protocol::EntityId* bgs::protocol::notification::v1::Notification::mutable_sender_account_id() {
  set_has_sender_account_id();
  if (sender_account_id_ == NULL) sender_account_id_ = new ::bgs::protocol::EntityId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.notification.v1.Notification.sender_account_id)
  return sender_account_id_;
}
