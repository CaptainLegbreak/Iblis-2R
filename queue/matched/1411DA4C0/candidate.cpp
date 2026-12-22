// bgs::protocol::recent_players::v1::client::RecentPlayerOptions::New, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::RecentPlayerOptions::SharedCtor() {
  _cached_size_ = 0;
  account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::RecentPlayerOptions::RecentPlayerOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.RecentPlayerOptions)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::RecentPlayerOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::RecentPlayerOptions::~RecentPlayerOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.RecentPlayerOptions)
  SharedDtor();
}

// 0x00000001411DA4C0
bgs::protocol::recent_players::v1::client::RecentPlayerOptions* bgs::protocol::recent_players::v1::client::RecentPlayerOptions::New() const {
  return new RecentPlayerOptions;
}
