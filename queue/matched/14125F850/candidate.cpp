// bgs::protocol::recent_players::v1::client::SubscribeRequest::New, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::SubscribeRequest::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::SubscribeRequest::SubscribeRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.SubscribeRequest)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::SubscribeRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::SubscribeRequest::~SubscribeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.SubscribeRequest)
  SharedDtor();
}

// 0x000000014125F850
bgs::protocol::recent_players::v1::client::SubscribeRequest* bgs::protocol::recent_players::v1::client::SubscribeRequest::New() const {
  return new SubscribeRequest;
}
