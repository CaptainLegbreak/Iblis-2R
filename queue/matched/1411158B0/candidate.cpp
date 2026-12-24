// bgs::protocol::channel::v2::ChannelInvitation::mutable_inviter, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_ChannelInvitation_inviter
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static MemberDescription* MemberDescription_default_instance_;   // 0x0000000141D207E0
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::MemberDescription::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = NULL;
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::MemberDescription::MemberDescription()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.MemberDescription)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::MemberDescription::SharedDtor() {
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (this != MemberDescription_default_instance_) {
    delete id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::MemberDescription::~MemberDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.MemberDescription)
  SharedDtor();
}

// 0x00000001411158B0
::bgs::protocol::channel::v2::MemberDescription* bgs::protocol::channel::v2::ChannelInvitation::mutable_inviter() {
  set_has_inviter();
  if (inviter_ == NULL) inviter_ = new ::bgs::protocol::channel::v2::MemberDescription;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.ChannelInvitation.inviter)
  return inviter_;
}
