// bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::~AddRecentPlayersRequest, as protoc wrote it in recent_players_service.pb.cc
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

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::SharedDtor() {
  if (this != AddRecentPlayersRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::~AddRecentPlayersRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.AddRecentPlayersRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::AddRecentPlayersRequest() {}

// 0x00000001412608E0 thunk vdtor:bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest
