// bgs::protocol::leaderboard::v1::client::GetRanksByPositionResponse::~GetRanksByPositionResponse, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::GetRanksByPositionResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::GetRanksByPositionResponse::~GetRanksByPositionResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.GetRanksByPositionResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::leaderboard::v1::client::GetRanksByPositionResponse::GetRanksByPositionResponse() {}

// 0x00000001411B15A0 thunk vdtor:bgs::protocol::leaderboard::v1::client::GetRanksByPositionResponse
