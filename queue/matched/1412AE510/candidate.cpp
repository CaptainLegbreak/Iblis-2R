// bgs::protocol::presence::v1::SubscribeNotification::New, as protoc wrote it in presence_listener.pb.cc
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
static SubscribeNotification* SubscribeNotification_default_instance_;   // 0x0000000141E104C8
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::presence::v1::SubscribeNotification::SharedCtor() {
  _cached_size_ = 0;
  subscriber_id_ = NULL;
  subscriber_program_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::SubscribeNotification::SubscribeNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.SubscribeNotification)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::SubscribeNotification::SharedDtor() {
  if (this != SubscribeNotification_default_instance_) {
    delete subscriber_id_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::SubscribeNotification::~SubscribeNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.SubscribeNotification)
  SharedDtor();
}

// 0x00000001412AE510
bgs::protocol::presence::v1::SubscribeNotification* bgs::protocol::presence::v1::SubscribeNotification::New() const {
  return new SubscribeNotification;
}
