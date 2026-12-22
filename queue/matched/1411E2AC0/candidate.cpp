// bgs::protocol::channel::v2::GetChannelResponse::~GetChannelResponse, as protoc wrote it in channel_service.pb.cc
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

IBLIS_SHDTOR void bgs::protocol::channel::v2::GetChannelResponse::SharedDtor() {
  if (this != GetChannelResponse_default_instance_) {
    delete channel_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::GetChannelResponse::~GetChannelResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.GetChannelResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::GetChannelResponse::GetChannelResponse() {}

// 0x00000001411E2AC0 thunk vdtor:bgs::protocol::channel::v2::GetChannelResponse
