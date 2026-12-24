// RepeatedPtrField<bgs::protocol::channel::v2::RoleAssignment>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace channel { namespace v2 { class RoleAssignment; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::channel::v2::RoleAssignment* RepeatedPtrField< ::bgs::protocol::channel::v2::RoleAssignment>::Add();   // 0x0000000141174210
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::RoleAssignment::SharedCtor() {
  _cached_size_ = 0;
  member_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::RoleAssignment::RoleAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.RoleAssignment)
}

namespace google {
namespace protobuf {

// 0x0000000141174210
template <> ::bgs::protocol::channel::v2::RoleAssignment* RepeatedPtrField< ::bgs::protocol::channel::v2::RoleAssignment>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
