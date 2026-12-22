// bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::~LogonQueueUpdateNotification, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LogonQueueUpdateNotification* LogonQueueUpdateNotification_default_instance_;   // 0x0000000141E10388
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::SharedDtor() {
  if (this != LogonQueueUpdateNotification_default_instance_) {
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::~LogonQueueUpdateNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v2.client.LogonQueueUpdateNotification)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::LogonQueueUpdateNotification() {}

// 0x000000014128BE60 thunk vdtor:bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification
