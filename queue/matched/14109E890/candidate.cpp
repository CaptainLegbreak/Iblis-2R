// bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::mutable_options, as protoc wrote it in recent_players_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ClearRecentPlayersRequest_options
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions::SharedCtor() {
  _cached_size_ = 0;
  program_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions::ClearRecentPlayersOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.ClearRecentPlayersOptions)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions::~ClearRecentPlayersOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.ClearRecentPlayersOptions)
  SharedDtor();
}

// 0x000000014109E890
::bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions* bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.recent_players.v1.client.ClearRecentPlayersRequest.options)
  return options_;
}
