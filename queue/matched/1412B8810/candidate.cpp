// bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::~RecentPlayersRemovedNotification, as protoc wrote it in recent_players_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::~RecentPlayersRemovedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.RecentPlayersRemovedNotification)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::RecentPlayersRemovedNotification() {}

// 0x00000001412B8810 thunk vdtor:bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification
