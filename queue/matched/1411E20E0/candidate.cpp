// bgs::protocol::channel::v2::GetChannelRequest::New, as protoc wrote it in channel_service.pb.cc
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

IBLIS_SHCTOR void bgs::protocol::channel::v2::GetChannelRequest::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  channel_id_ = NULL;
  fetch_attributes_ = false;
  fetch_members_ = false;
  fetch_invitations_ = false;
  fetch_roles_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::GetChannelRequest::GetChannelRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.GetChannelRequest)
}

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

// 0x00000001411E20E0
bgs::protocol::channel::v2::GetChannelRequest* bgs::protocol::channel::v2::GetChannelRequest::New() const {
  return new GetChannelRequest;
}
