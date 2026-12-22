// bgs::protocol::whisper::v1::SetTypingIndicatorRequest::New, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::whisper::v1::SetTypingIndicatorRequest::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  target_id_ = NULL;
  action_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::SetTypingIndicatorRequest::SetTypingIndicatorRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.SetTypingIndicatorRequest)
}

// 0x000000014125ADD0
bgs::protocol::whisper::v1::SetTypingIndicatorRequest* bgs::protocol::whisper::v1::SetTypingIndicatorRequest::New() const {
  return new SetTypingIndicatorRequest;
}
