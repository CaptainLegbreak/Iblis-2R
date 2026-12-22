// bgs::protocol::channel::v2::GetChannelRequest::~GetChannelRequest, as protoc wrote it in channel_service.pb.cc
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
static GetChannelRequest* GetChannelRequest_default_instance_;   // 0x0000000141E0FD70
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v2::GetChannelRequest::SharedDtor() {
  if (this != GetChannelRequest_default_instance_) {
    delete agent_id_;
    delete channel_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::GetChannelRequest::~GetChannelRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.GetChannelRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::GetChannelRequest::GetChannelRequest() {}

// 0x00000001411E2040 thunk vdtor:bgs::protocol::channel::v2::GetChannelRequest
