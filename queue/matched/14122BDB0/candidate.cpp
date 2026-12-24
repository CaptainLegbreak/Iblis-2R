// RepeatedPtrField<bgs::protocol::block_list::v1::client::UnblockPlayerAssignment>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace block_list { namespace v1 { namespace client { class UnblockPlayerAssignment; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment* RepeatedPtrField< ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment>::Add();   // 0x000000014122BDB0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::UnblockPlayerAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.block_list.v1.client.UnblockPlayerAssignment)
}

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::~UnblockPlayerAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.UnblockPlayerAssignment)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014122BDB0
template <> ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment* RepeatedPtrField< ::bgs::protocol::block_list::v1::client::UnblockPlayerAssignment>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
