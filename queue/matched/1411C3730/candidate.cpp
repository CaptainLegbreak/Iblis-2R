// bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::New, as protoc wrote it in game_utilities_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/game_utilities_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::ProcessTaskRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.game_utilities.v2.client.ProcessTaskRequest)
}

IBLIS_SHDTOR void bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::~ProcessTaskRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.game_utilities.v2.client.ProcessTaskRequest)
  SharedDtor();
}

// 0x00000001411C3730
bgs::protocol::game_utilities::v2::client::ProcessTaskRequest* bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::New() const {
  return new ProcessTaskRequest;
}
