// bgs::protocol::friends::v2::client::ReceivedInvitation::mutable_inviter, as protoc wrote it in friends_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_ReceivedInvitation_inviter
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static UserDescription* UserDescription_default_instance_;   // 0x0000000141D20A08
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::UserDescription::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  account_id_ = GOOGLE_ULONGLONG(0);
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  full_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::UserDescription::UserDescription()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.UserDescription)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::UserDescription::SharedDtor() {
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (full_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete full_name_;
  }
  if (this != UserDescription_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::UserDescription::~UserDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.UserDescription)
  SharedDtor();
}

// 0x000000014114AFE0
::bgs::protocol::friends::v2::client::UserDescription* bgs::protocol::friends::v2::client::ReceivedInvitation::mutable_inviter() {
  set_has_inviter();
  if (inviter_ == NULL) inviter_ = new ::bgs::protocol::friends::v2::client::UserDescription;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.friends.v2.client.ReceivedInvitation.inviter)
  return inviter_;
}
