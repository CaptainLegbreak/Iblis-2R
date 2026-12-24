// RepeatedPtrField<bgs::protocol::leaderboard::v1::client::Rank>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace leaderboard { namespace v1 { namespace client { class Rank; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::leaderboard::v1::client::Rank* RepeatedPtrField< ::bgs::protocol::leaderboard::v1::client::Rank>::Add();   // 0x0000000141130380
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v1/leaderboard_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace leaderboard {
namespace v1 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Rank* Rank_default_instance_;   // 0x0000000141D20C20
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::leaderboard::v1::client::Rank::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  user_ = NULL;
  leaderboard_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  entity_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  creation_time_ms_ = GOOGLE_ULONGLONG(0);
  position_ = GOOGLE_ULONGLONG(0);
  score_ = NULL;
  payload_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  version_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::leaderboard::v1::client::Rank::Rank()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.leaderboard.v1.client.Rank)
}

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::Rank::SharedDtor() {
  if (leaderboard_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete leaderboard_id_;
  }
  if (entity_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete entity_id_;
  }
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (payload_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete payload_;
  }
  if (this != Rank_default_instance_) {
    delete user_;
    delete score_;
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::Rank::~Rank() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.Rank)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x0000000141130380
template <> ::bgs::protocol::leaderboard::v1::client::Rank* RepeatedPtrField< ::bgs::protocol::leaderboard::v1::client::Rank>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
