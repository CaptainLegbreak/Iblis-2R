// bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::New, as protoc wrote it in recent_players_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::SharedCtor() {
  _cached_size_ = 0;
  agent_account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::RecentPlayersRemovedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.RecentPlayersRemovedNotification)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::~RecentPlayersRemovedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.RecentPlayersRemovedNotification)
  SharedDtor();
}

// 0x00000001412B8890
bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification* bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::New() const {
  return new RecentPlayersRemovedNotification;
}
