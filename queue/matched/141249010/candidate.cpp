// RepeatedPtrField<bgs::protocol::friends::v2::client::FriendStateAssignment>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace friends { namespace v2 { namespace client { class FriendStateAssignment; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::friends::v2::client::FriendStateAssignment* RepeatedPtrField< ::bgs::protocol::friends::v2::client::FriendStateAssignment>::Add();   // 0x0000000141249010
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::FriendStateAssignment::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  level_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::FriendStateAssignment::FriendStateAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.FriendStateAssignment)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::FriendStateAssignment::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::FriendStateAssignment::~FriendStateAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.FriendStateAssignment)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x0000000141249010
template <> ::bgs::protocol::friends::v2::client::FriendStateAssignment* RepeatedPtrField< ::bgs::protocol::friends::v2::client::FriendStateAssignment>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
