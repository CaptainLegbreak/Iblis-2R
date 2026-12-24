// RepeatedPtrField<bgs::protocol::friends::v2::client::RemovedFriendAssignment>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace friends { namespace v2 { namespace client { class RemovedFriendAssignment; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::friends::v2::client::RemovedFriendAssignment* RepeatedPtrField< ::bgs::protocol::friends::v2::client::RemovedFriendAssignment>::Add();   // 0x00000001411C4510
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::RemovedFriendAssignment::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::RemovedFriendAssignment::RemovedFriendAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.RemovedFriendAssignment)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::RemovedFriendAssignment::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::RemovedFriendAssignment::~RemovedFriendAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.RemovedFriendAssignment)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001411C4510
template <> ::bgs::protocol::friends::v2::client::RemovedFriendAssignment* RepeatedPtrField< ::bgs::protocol::friends::v2::client::RemovedFriendAssignment>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
