// bgs::protocol::channel::v2::SendInvitationOptions::New, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendInvitationOptions* SendInvitationOptions_default_instance_;   // 0x0000000141E0FA40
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

// 0x00000001411A8BE0
bgs::protocol::channel::v2::SendInvitationOptions* bgs::protocol::channel::v2::SendInvitationOptions::New() const {
  return new SendInvitationOptions;
}
