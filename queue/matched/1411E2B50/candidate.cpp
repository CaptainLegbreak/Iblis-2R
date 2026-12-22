// bgs::protocol::channel::v2::GetChannelResponse::New, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetChannelResponse* GetChannelResponse_default_instance_;   // 0x0000000141E0FD20
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::GetChannelResponse::SharedCtor() {
  _cached_size_ = 0;
  channel_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::GetChannelResponse::GetChannelResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.GetChannelResponse)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::GetChannelResponse::SharedDtor() {
  if (this != GetChannelResponse_default_instance_) {
    delete channel_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::GetChannelResponse::~GetChannelResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.GetChannelResponse)
  SharedDtor();
}

// 0x00000001411E2B50
bgs::protocol::channel::v2::GetChannelResponse* bgs::protocol::channel::v2::GetChannelResponse::New() const {
  return new GetChannelResponse;
}
