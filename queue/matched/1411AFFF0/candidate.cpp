// bgs::protocol::leaderboard::v1::client::GetRanksRequest::~GetRanksRequest, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace leaderboard {
namespace v1 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetRanksRequest* GetRanksRequest_default_instance_;   // 0x0000000141E0FA90
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::GetRanksRequest::SharedDtor() {
  if (leaderboard_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete leaderboard_id_;
  }
  if (this != GetRanksRequest_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::GetRanksRequest::~GetRanksRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.GetRanksRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::leaderboard::v1::client::GetRanksRequest::GetRanksRequest() {}

// 0x00000001411AFFF0 thunk vdtor:bgs::protocol::leaderboard::v1::client::GetRanksRequest
