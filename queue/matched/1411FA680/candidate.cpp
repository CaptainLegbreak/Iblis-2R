// bgs::protocol::channel::v2::membership::SubscribeResponse::New, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
namespace membership {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SubscribeResponse* SubscribeResponse_default_instance_;   // 0x0000000141E0FDB8
}  // namespace membership
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::membership::SubscribeResponse::SharedCtor() {
  _cached_size_ = 0;
  state_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::membership::SubscribeResponse::SubscribeResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.membership.SubscribeResponse)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::membership::SubscribeResponse::SharedDtor() {
  if (this != SubscribeResponse_default_instance_) {
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::membership::SubscribeResponse::~SubscribeResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.membership.SubscribeResponse)
  SharedDtor();
}

// 0x00000001411FA680
bgs::protocol::channel::v2::membership::SubscribeResponse* bgs::protocol::channel::v2::membership::SubscribeResponse::New() const {
  return new SubscribeResponse;
}
