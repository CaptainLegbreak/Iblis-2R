// bgs::protocol::notification::v1::PublishRequest::mutable_target, as protoc wrote it in notification_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_PublishRequest_target
#include "bgs/low/pb/client/notification_service.pb.h"
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Target* Target_default_instance_;   // 0x0000000141E10158
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v1::Target::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  identity_ = NULL;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v1::Target::Target()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v1.Target)
}

IBLIS_SHDTOR void bgs::protocol::notification::v1::Target::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (this != Target_default_instance_) {
    delete identity_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v1::Target::~Target() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v1.Target)
  SharedDtor();
}

// 0x000000014111EA60
::bgs::protocol::notification::v1::Target* bgs::protocol::notification::v1::PublishRequest::mutable_target() {
  set_has_target();
  if (target_ == NULL) target_ = new ::bgs::protocol::notification::v1::Target;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.notification.v1.PublishRequest.target)
  return target_;
}
