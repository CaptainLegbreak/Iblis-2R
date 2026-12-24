// bgs::protocol::channel::v1::MemberState::New, as protoc wrote it in channel_types.pb.cc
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
static MemberState* MemberState_default_instance_;   // 0x0000000141E10430
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v1::MemberState::SharedCtor() {
  _cached_size_ = 0;
  privileges_ = GOOGLE_ULONGLONG(0);
  info_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v1::MemberState::MemberState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v1.MemberState)
}

IBLIS_SHDTOR void bgs::protocol::channel::v1::MemberState::SharedDtor() {
  if (this != MemberState_default_instance_) {
    delete info_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::MemberState::~MemberState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.MemberState)
  SharedDtor();
}

// 0x000000014129CD90
bgs::protocol::channel::v1::MemberState* bgs::protocol::channel::v1::MemberState::New() const {
  return new MemberState;
}
