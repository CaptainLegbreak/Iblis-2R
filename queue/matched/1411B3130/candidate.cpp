// bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::New, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::GetRanksByEntityRangeResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.leaderboard.v1.client.GetRanksByEntityRangeResponse)
}

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::~GetRanksByEntityRangeResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.GetRanksByEntityRangeResponse)
  SharedDtor();
}

// 0x00000001411B3130
bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse* bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::New() const {
  return new GetRanksByEntityRangeResponse;
}
