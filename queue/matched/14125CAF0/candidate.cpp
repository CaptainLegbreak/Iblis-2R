// bgs::protocol::whisper::v1::GetWhisperMessagesResponse::New, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::whisper::v1::GetWhisperMessagesResponse::SharedCtor() {
  _cached_size_ = 0;
  continuation_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::GetWhisperMessagesResponse::GetWhisperMessagesResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
}

IBLIS_SHDTOR void bgs::protocol::whisper::v1::GetWhisperMessagesResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::GetWhisperMessagesResponse::~GetWhisperMessagesResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
  SharedDtor();
}

// 0x000000014125CAF0
bgs::protocol::whisper::v1::GetWhisperMessagesResponse* bgs::protocol::whisper::v1::GetWhisperMessagesResponse::New() const {
  return new GetWhisperMessagesResponse;
}
