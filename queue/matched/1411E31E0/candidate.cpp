// bgs::protocol::channel::v2::GetPublicChannelTypesRequest::New, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::GetPublicChannelTypesRequest::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  options_ = NULL;
  continuation_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::GetPublicChannelTypesRequest::GetPublicChannelTypesRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.GetPublicChannelTypesRequest)
}

// 0x00000001411E31E0
bgs::protocol::channel::v2::GetPublicChannelTypesRequest* bgs::protocol::channel::v2::GetPublicChannelTypesRequest::New() const {
  return new GetPublicChannelTypesRequest;
}
