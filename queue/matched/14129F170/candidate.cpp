// RepeatedPtrField<bgs::protocol::channel::v1::Member>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace channel { namespace v1 { class Member; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::channel::v1::Member* RepeatedPtrField< ::bgs::protocol::channel::v1::Member>::Add();   // 0x000000014129F170
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Member* Member_default_instance_;   // 0x0000000141E10400
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v1::Member::SharedCtor() {
  _cached_size_ = 0;
  identity_ = NULL;
  state_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v1::Member::Member()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v1.Member)
}

IBLIS_SHDTOR void bgs::protocol::channel::v1::Member::SharedDtor() {
  if (this != Member_default_instance_) {
    delete identity_;
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::Member::~Member() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.Member)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014129F170
template <> ::bgs::protocol::channel::v1::Member* RepeatedPtrField< ::bgs::protocol::channel::v1::Member>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
