// bgs::protocol::channel::v2::SetTypingIndicatorRequest::New, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::SetTypingIndicatorRequest::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  channel_id_ = NULL;
  action_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::SetTypingIndicatorRequest::SetTypingIndicatorRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.SetTypingIndicatorRequest)
}

// 0x00000001411E7F90
bgs::protocol::channel::v2::SetTypingIndicatorRequest* bgs::protocol::channel::v2::SetTypingIndicatorRequest::New() const {
  return new SetTypingIndicatorRequest;
}
