// bgs::protocol::notification::v1::Subscription::~Subscription, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Subscription* Subscription_default_instance_;   // 0x0000000141E10140
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::notification::v1::Subscription::SharedDtor() {
  if (this != Subscription_default_instance_) {
    delete subscriber_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v1::Subscription::~Subscription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v1.Subscription)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::notification::v1::Subscription::Subscription() {}

// 0x0000000141254180 thunk vdtor:bgs::protocol::notification::v1::Subscription
