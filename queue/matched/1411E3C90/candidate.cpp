// bgs::protocol::channel::v2::GetPublicChannelTypesResponse::New, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::GetPublicChannelTypesResponse::SharedCtor() {
  _cached_size_ = 0;
  continuation_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::GetPublicChannelTypesResponse::GetPublicChannelTypesResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.GetPublicChannelTypesResponse)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::GetPublicChannelTypesResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::GetPublicChannelTypesResponse::~GetPublicChannelTypesResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.GetPublicChannelTypesResponse)
  SharedDtor();
}

// 0x00000001411E3C90
bgs::protocol::channel::v2::GetPublicChannelTypesResponse* bgs::protocol::channel::v2::GetPublicChannelTypesResponse::New() const {
  return new GetPublicChannelTypesResponse;
}
