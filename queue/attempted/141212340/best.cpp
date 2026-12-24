// bgs::protocol::channel::v1::MemberState::mutable_info, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_MemberState_info
#include "bgs/low/pb/client/channel_types.pb.h"
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static MemberAccountInfo* MemberAccountInfo_default_instance_;   // 0x0000000141D211E0
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v1::MemberAccountInfo::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v1::MemberAccountInfo::MemberAccountInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v1.MemberAccountInfo)
}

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

// 0x0000000141212340
::bgs::protocol::channel::v1::MemberAccountInfo* bgs::protocol::channel::v1::MemberState::mutable_info() {
  set_has_info();
  if (info_ == NULL) info_ = new ::bgs::protocol::channel::v1::MemberAccountInfo;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v1.MemberState.info)
  return info_;
}
