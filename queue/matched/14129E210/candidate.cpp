// bgs::protocol::channel::v1::SubscriberId::New, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SubscriberId* SubscriberId_default_instance_;   // 0x0000000141E10448
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v1::SubscriberId::SharedCtor() {
  _cached_size_ = 0;
  account_ = NULL;
  game_account_ = NULL;
  process_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v1::SubscriberId::SubscriberId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v1.SubscriberId)
}

IBLIS_SHDTOR void bgs::protocol::channel::v1::SubscriberId::SharedDtor() {
  if (this != SubscriberId_default_instance_) {
    delete account_;
    delete game_account_;
    delete process_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::SubscriberId::~SubscriberId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.SubscriberId)
  SharedDtor();
}

// 0x000000014129E210
bgs::protocol::channel::v1::SubscriberId* bgs::protocol::channel::v1::SubscriberId::New() const {
  return new SubscriberId;
}
