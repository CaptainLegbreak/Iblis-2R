// bgs::protocol::notification::v2::client::SendNotificationRequest::New, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendNotificationRequest* SendNotificationRequest_default_instance_;   // 0x0000000141E10120
}  // namespace client
}  // namespace v2
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v2::client::SendNotificationRequest::SharedCtor() {
  _cached_size_ = 0;
  options_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v2::client::SendNotificationRequest::SendNotificationRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v2.client.SendNotificationRequest)
}

IBLIS_SHDTOR void bgs::protocol::notification::v2::client::SendNotificationRequest::SharedDtor() {
  if (this != SendNotificationRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v2::client::SendNotificationRequest::~SendNotificationRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v2.client.SendNotificationRequest)
  SharedDtor();
}

// 0x000000014124FC00
bgs::protocol::notification::v2::client::SendNotificationRequest* bgs::protocol::notification::v2::client::SendNotificationRequest::New() const {
  return new SendNotificationRequest;
}
