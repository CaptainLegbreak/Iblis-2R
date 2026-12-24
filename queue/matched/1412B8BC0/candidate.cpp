// RepeatedPtrField<bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace recent_players { namespace v1 { namespace client { class RecentPlayerRemovedAssignment; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment* RepeatedPtrField< ::bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment>::Add();   // 0x00000001412B8BC0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment::RecentPlayerRemovedAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.RecentPlayerRemovedAssignment)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment::~RecentPlayerRemovedAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.RecentPlayerRemovedAssignment)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001412B8BC0
template <> ::bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment* RepeatedPtrField< ::bgs::protocol::recent_players::v1::client::RecentPlayerRemovedAssignment>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
