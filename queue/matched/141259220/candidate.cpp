// bgs::protocol::whisper::v1::SubscribeResponse::New, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::whisper::v1::SubscribeResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::SubscribeResponse::SubscribeResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.SubscribeResponse)
}

IBLIS_SHDTOR void bgs::protocol::whisper::v1::SubscribeResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::SubscribeResponse::~SubscribeResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.SubscribeResponse)
  SharedDtor();
}

// 0x0000000141259220
bgs::protocol::whisper::v1::SubscribeResponse* bgs::protocol::whisper::v1::SubscribeResponse::New() const {
  return new SubscribeResponse;
}
