// bgs::protocol::notification::v1::PublishRequest::mutable_notification, as protoc wrote it in notification_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_PublishRequest_notification
#include "bgs/low/pb/client/notification_service.pb.h"
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Notification* Notification_default_instance_;   // 0x0000000141E10148
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v1::Notification::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  sender_id_ = NULL;
  target_id_ = NULL;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  sender_account_id_ = NULL;
  target_account_id_ = NULL;
  sender_battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  target_battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  forwarding_identity_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v1::Notification::Notification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v1.Notification)
}

IBLIS_SHDTOR void bgs::protocol::notification::v1::Notification::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (sender_battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete sender_battle_tag_;
  }
  if (target_battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete target_battle_tag_;
  }
  if (this != Notification_default_instance_) {
    delete sender_id_;
    delete target_id_;
    delete sender_account_id_;
    delete target_account_id_;
    delete forwarding_identity_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v1::Notification::~Notification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v1.Notification)
  SharedDtor();
}

// 0x000000014111EB20
::bgs::protocol::notification::v1::Notification* bgs::protocol::notification::v1::PublishRequest::mutable_notification() {
  set_has_notification();
  if (notification_ == NULL) notification_ = new ::bgs::protocol::notification::v1::Notification;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.notification.v1.PublishRequest.notification)
  return notification_;
}
