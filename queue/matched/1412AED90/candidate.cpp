// bgs::protocol::presence::v1::StateChangedNotification::New, as protoc wrote it in presence_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/presence_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static StateChangedNotification* StateChangedNotification_default_instance_;   // 0x0000000141E104D0
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::presence::v1::StateChangedNotification::SharedCtor() {
  _cached_size_ = 0;
  subscriber_id_ = NULL;
  subscriber_program_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::StateChangedNotification::StateChangedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.StateChangedNotification)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::StateChangedNotification::SharedDtor() {
  if (this != StateChangedNotification_default_instance_) {
    delete subscriber_id_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::StateChangedNotification::~StateChangedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.StateChangedNotification)
  SharedDtor();
}

// 0x00000001412AED90
bgs::protocol::presence::v1::StateChangedNotification* bgs::protocol::presence::v1::StateChangedNotification::New() const {
  return new StateChangedNotification;
}
