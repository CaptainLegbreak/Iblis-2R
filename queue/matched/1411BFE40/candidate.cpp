// RepeatedPtrField<bgs::protocol::friends::v2::client::FriendOfFriend>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace friends { namespace v2 { namespace client { class FriendOfFriend; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::friends::v2::client::FriendOfFriend* RepeatedPtrField< ::bgs::protocol::friends::v2::client::FriendOfFriend>::Add();   // 0x00000001411BFE40
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FriendOfFriend* FriendOfFriend_default_instance_;   // 0x0000000141D209D8
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::FriendOfFriend::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  level_ = 0u;
  full_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::FriendOfFriend::FriendOfFriend()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.FriendOfFriend)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::FriendOfFriend::SharedDtor() {
  if (full_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete full_name_;
  }
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (this != FriendOfFriend_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::FriendOfFriend::~FriendOfFriend() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.FriendOfFriend)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001411BFE40
template <> ::bgs::protocol::friends::v2::client::FriendOfFriend* RepeatedPtrField< ::bgs::protocol::friends::v2::client::FriendOfFriend>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
