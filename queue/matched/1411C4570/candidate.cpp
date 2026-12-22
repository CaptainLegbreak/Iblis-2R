// bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::New, as protoc wrote it in game_utilities_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/game_utilities_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::GetAllValuesForAttributeResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeResponse)
}

IBLIS_SHDTOR void bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::~GetAllValuesForAttributeResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeResponse)
  SharedDtor();
}

// 0x00000001411C4570
bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse* bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::New() const {
  return new GetAllValuesForAttributeResponse;
}
