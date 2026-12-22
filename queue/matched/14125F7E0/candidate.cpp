// bgs::protocol::recent_players::v1::client::SubscribeRequest::~SubscribeRequest, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::SubscribeRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::SubscribeRequest::~SubscribeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.SubscribeRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::recent_players::v1::client::SubscribeRequest::SubscribeRequest() {}

// 0x000000014125F7E0 thunk vdtor:bgs::protocol::recent_players::v1::client::SubscribeRequest
