// bgs::protocol::leaderboard::v1::client::Score::~Score, as protoc wrote it in leaderboard_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::leaderboard::v1::client::Score::Score() {}

// 0x0000000141206540 thunk vdtor:bgs::protocol::leaderboard::v1::client::Score
