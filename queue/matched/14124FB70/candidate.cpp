// bgs::protocol::notification::v2::client::SendNotificationRequest::~SendNotificationRequest, as protoc wrote it in notification_service.pb.cc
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

IBLIS_SHDTOR void bgs::protocol::notification::v2::client::SendNotificationRequest::SharedDtor() {
  if (this != SendNotificationRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v2::client::SendNotificationRequest::~SendNotificationRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v2.client.SendNotificationRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::notification::v2::client::SendNotificationRequest::SendNotificationRequest() {}

// 0x000000014124FB70 thunk vdtor:bgs::protocol::notification::v2::client::SendNotificationRequest
