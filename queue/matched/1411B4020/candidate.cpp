// bgs::protocol::leaderboard::v1::client::GetRanksByClubIdRequest::New, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace leaderboard {
namespace v1 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetRanksByClubIdRequest* GetRanksByClubIdRequest_default_instance_;   // 0x0000000141E0FA50
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::leaderboard::v1::client::GetRanksByClubIdRequest::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  leaderboard_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  club_id_ = GOOGLE_ULONGLONG(0);
  continuation_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::leaderboard::v1::client::GetRanksByClubIdRequest::GetRanksByClubIdRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.leaderboard.v1.client.GetRanksByClubIdRequest)
}

IBLIS_SHDTOR void bgs::protocol::leaderboard::v1::client::GetRanksByClubIdRequest::SharedDtor() {
  if (leaderboard_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete leaderboard_id_;
  }
  if (this != GetRanksByClubIdRequest_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::leaderboard::v1::client::GetRanksByClubIdRequest::~GetRanksByClubIdRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.leaderboard.v1.client.GetRanksByClubIdRequest)
  SharedDtor();
}

// 0x00000001411B4020
bgs::protocol::leaderboard::v1::client::GetRanksByClubIdRequest* bgs::protocol::leaderboard::v1::client::GetRanksByClubIdRequest::New() const {
  return new GetRanksByClubIdRequest;
}
