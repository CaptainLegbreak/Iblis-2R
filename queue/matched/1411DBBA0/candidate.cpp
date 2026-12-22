// bgs::protocol::recent_players::v1::client::RecentPlayersState::~RecentPlayersState, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::RecentPlayersState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::RecentPlayersState::~RecentPlayersState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.RecentPlayersState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::recent_players::v1::client::RecentPlayersState::RecentPlayersState() {}

// 0x00000001411DBBA0 thunk vdtor:bgs::protocol::recent_players::v1::client::RecentPlayersState
