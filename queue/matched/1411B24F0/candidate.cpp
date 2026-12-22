// bgs::protocol::leaderboard::v1::client::GetRanksByPositionRangeResponse::New, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::leaderboard::v1::client::GetRanksByPositionRangeResponse::SharedCtor() {
  _cached_size_ = 0;
  total_count_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::leaderboard::v1::client::GetRanksByPositionRangeResponse::GetRanksByPositionRangeResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.leaderboard.v1.client.GetRanksByPositionRangeResponse)
}

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::GetRanksByPositionRangeResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::GetRanksByPositionRangeResponse::~GetRanksByPositionRangeResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.GetRanksByPositionRangeResponse)
  SharedDtor();
}

// 0x00000001411B24F0
bgs::protocol::leaderboard::v1::client::GetRanksByPositionRangeResponse* bgs::protocol::leaderboard::v1::client::GetRanksByPositionRangeResponse::New() const {
  return new GetRanksByPositionRangeResponse;
}
