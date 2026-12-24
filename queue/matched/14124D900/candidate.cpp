// bgs::protocol::notification::v2::client::SendNotificationOptions::New, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendNotificationOptions* SendNotificationOptions_default_instance_;   // 0x0000000141E10108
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

// 0x000000014124D900
bgs::protocol::notification::v2::client::SendNotificationOptions* bgs::protocol::notification::v2::client::SendNotificationOptions::New() const {
  return new SendNotificationOptions;
}
