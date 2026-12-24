// bgs::protocol::presence::v1::BatchSubscribeResponse::New, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::presence::v1::BatchSubscribeResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::BatchSubscribeResponse::BatchSubscribeResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.BatchSubscribeResponse)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::BatchSubscribeResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::BatchSubscribeResponse::~BatchSubscribeResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.BatchSubscribeResponse)
  SharedDtor();
}

// 0x0000000141221B00
bgs::protocol::presence::v1::BatchSubscribeResponse* bgs::protocol::presence::v1::BatchSubscribeResponse::New() const {
  return new BatchSubscribeResponse;
}
