// bgs::protocol::notification::v2::client::SendNotificationOptions::~SendNotificationOptions, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::notification::v2::client::SendNotificationOptions::SendNotificationOptions() {}

// 0x000000014124D7F0 thunk vdtor:bgs::protocol::notification::v2::client::SendNotificationOptions
