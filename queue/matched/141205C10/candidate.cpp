// bgs::protocol::leaderboard::v1::client::Rank::mutable_score, as protoc wrote it in leaderboard_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_Rank_score
#include "bgs/low/pb/client/api/client/v1/leaderboard_types.pb.h"
#include "bgs/low/pb/client/api/client/v1/leaderboard_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace leaderboard {
namespace v1 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Score* Score_default_instance_;   // 0x0000000141E0FE48
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::leaderboard::v1::client::Score::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  value_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::leaderboard::v1::client::Score::Score()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.leaderboard.v1.client.Score)
}

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::Score::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (this != Score_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::Score::~Score() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.Score)
  SharedDtor();
}

// 0x0000000141205C10
::bgs::protocol::leaderboard::v1::client::Score* bgs::protocol::leaderboard::v1::client::Rank::mutable_score() {
  set_has_score();
  if (score_ == NULL) score_ = new ::bgs::protocol::leaderboard::v1::client::Score;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.leaderboard.v1.client.Rank.score)
  return score_;
}
