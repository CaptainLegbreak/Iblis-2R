// bgs::protocol::channel::v1::Member::mutable_state, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_Member_state
#include "bgs/low/pb/client/channel_types.pb.h"
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static MemberState* MemberState_default_instance_;   // 0x0000000141D21218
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

// 0x0000000141212480
::bgs::protocol::channel::v1::MemberState* bgs::protocol::channel::v1::Member::mutable_state() {
  set_has_state();
  if (state_ == NULL) state_ = new ::bgs::protocol::channel::v1::MemberState;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v1.Member.state)
  return state_;
}
