// RepeatedPtrField<bgs::protocol::channel::v2::MemberStateAssignment>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace channel { namespace v2 { class MemberStateAssignment; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::channel::v2::MemberStateAssignment* RepeatedPtrField< ::bgs::protocol::channel::v2::MemberStateAssignment>::Add();   // 0x00000001411E1EE0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static MemberStateAssignment* MemberStateAssignment_default_instance_;   // 0x0000000141D21308
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::MemberStateAssignment::SharedCtor() {
  _cached_size_ = 0;
  member_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::MemberStateAssignment::MemberStateAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.MemberStateAssignment)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::MemberStateAssignment::SharedDtor() {
  if (this != MemberStateAssignment_default_instance_) {
    delete member_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::MemberStateAssignment::~MemberStateAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.MemberStateAssignment)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001411E1EE0
template <> ::bgs::protocol::channel::v2::MemberStateAssignment* RepeatedPtrField< ::bgs::protocol::channel::v2::MemberStateAssignment>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
