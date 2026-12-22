// bgs::protocol::channel::v1::MemberAccountInfo::~MemberAccountInfo, as protoc wrote it in channel_types.pb.cc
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
static MemberAccountInfo* MemberAccountInfo_default_instance_;   // 0x0000000141E10410
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v1::MemberAccountInfo::SharedDtor() {
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (this != MemberAccountInfo_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::MemberAccountInfo::~MemberAccountInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.MemberAccountInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v1::MemberAccountInfo::MemberAccountInfo() {}

// 0x000000014129C7C0 thunk vdtor:bgs::protocol::channel::v1::MemberAccountInfo
