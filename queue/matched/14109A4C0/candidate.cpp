// bgs::protocol::notification::v2::client::SendNotificationRequest::mutable_options, as protoc wrote it in notification_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_SendNotificationRequest_options
#include "bgs/low/pb/client/api/client/v2/notification_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendNotificationOptions* SendNotificationOptions_default_instance_;   // 0x0000000141D20EE8
}  // namespace client
}  // namespace v2
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v2::client::SendNotificationOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  target_account_id_ = GOOGLE_ULONGLONG(0);
  filter_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v2::client::SendNotificationOptions::SendNotificationOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v2.client.SendNotificationOptions)
}

IBLIS_SHDTOR void bgs::protocol::notification::v2::client::SendNotificationOptions::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (this != SendNotificationOptions_default_instance_) {
    delete filter_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v2::client::SendNotificationOptions::~SendNotificationOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v2.client.SendNotificationOptions)
  SharedDtor();
}

// 0x000000014109A4C0
::bgs::protocol::notification::v2::client::SendNotificationOptions* bgs::protocol::notification::v2::client::SendNotificationRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::notification::v2::client::SendNotificationOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.notification.v2.client.SendNotificationRequest.options)
  return options_;
}
