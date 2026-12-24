// bgs::protocol::leaderboard::v1::client::Score::New, as protoc wrote it in leaderboard_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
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

// 0x0000000141206630
bgs::protocol::leaderboard::v1::client::Score* bgs::protocol::leaderboard::v1::client::Score::New() const {
  return new Score;
}
