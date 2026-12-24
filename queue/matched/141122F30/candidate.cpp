// bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::mutable_options, as protoc wrote it in recent_players_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_AddRecentPlayersRequest_options
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::SharedCtor() {
  _cached_size_ = 0;
  program_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::AddRecentPlayersOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::~AddRecentPlayersOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions)
  SharedDtor();
}

// 0x0000000141122F30
::bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions* bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.recent_players.v1.client.AddRecentPlayersRequest.options)
  return options_;
}
