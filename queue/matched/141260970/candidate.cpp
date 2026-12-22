// bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::New, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace recent_players {
namespace v1 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AddRecentPlayersRequest* AddRecentPlayersRequest_default_instance_;   // 0x0000000141E101D8
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::SharedCtor() {
  _cached_size_ = 0;
  options_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::AddRecentPlayersRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.AddRecentPlayersRequest)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::SharedDtor() {
  if (this != AddRecentPlayersRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::~AddRecentPlayersRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.AddRecentPlayersRequest)
  SharedDtor();
}

// 0x0000000141260970
bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest* bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::New() const {
  return new AddRecentPlayersRequest;
}
