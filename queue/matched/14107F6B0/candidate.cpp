// bgs::protocol::channel::v2::SendInvitationRequest::mutable_options, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_SendInvitationRequest_options
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendInvitationOptions* SendInvitationOptions_default_instance_;   // 0x0000000141D207D0
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::SendInvitationOptions::SharedCtor() {
  _cached_size_ = 0;
  channel_id_ = NULL;
  target_id_ = NULL;
  slot_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::SendInvitationOptions::SendInvitationOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.SendInvitationOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::SendInvitationOptions::SharedDtor() {
  if (this != SendInvitationOptions_default_instance_) {
    delete channel_id_;
    delete target_id_;
    delete slot_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::SendInvitationOptions::~SendInvitationOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.SendInvitationOptions)
  SharedDtor();
}

// 0x000000014107F6B0
::bgs::protocol::channel::v2::SendInvitationOptions* bgs::protocol::channel::v2::SendInvitationRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::channel::v2::SendInvitationOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.SendInvitationRequest.options)
  return options_;
}
