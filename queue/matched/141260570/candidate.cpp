// bgs::protocol::recent_players::v1::client::GetStateResponse::New, as protoc wrote it in recent_players_service.pb.cc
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
static GetStateResponse* GetStateResponse_default_instance_;   // 0x0000000141E101C8
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::recent_players::v1::client::GetStateResponse::SharedCtor() {
  _cached_size_ = 0;
  state_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::recent_players::v1::client::GetStateResponse::GetStateResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.recent_players.v1.client.GetStateResponse)
}

IBLIS_SHDTOR void bgs::protocol::recent_players::v1::client::GetStateResponse::SharedDtor() {
  if (this != GetStateResponse_default_instance_) {
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::recent_players::v1::client::GetStateResponse::~GetStateResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.recent_players.v1.client.GetStateResponse)
  SharedDtor();
}

// 0x0000000141260570
bgs::protocol::recent_players::v1::client::GetStateResponse* bgs::protocol::recent_players::v1::client::GetStateResponse::New() const {
  return new GetStateResponse;
}
