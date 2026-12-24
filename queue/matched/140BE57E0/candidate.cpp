// bgs::protocol::channel::v2::CreateChannelOptions::mutable_member, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_CreateChannelOptions_member
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CreateMemberOptions* CreateMemberOptions_default_instance_;   // 0x0000000141D207B8
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::CreateMemberOptions::SharedCtor() {
  _cached_size_ = 0;
  member_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::CreateMemberOptions::CreateMemberOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.CreateMemberOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::CreateMemberOptions::SharedDtor() {
  if (this != CreateMemberOptions_default_instance_) {
    delete member_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::CreateMemberOptions::~CreateMemberOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.CreateMemberOptions)
  SharedDtor();
}

// 0x0000000140BE57E0
::bgs::protocol::channel::v2::CreateMemberOptions* bgs::protocol::channel::v2::CreateChannelOptions::mutable_member() {
  set_has_member();
  if (member_ == NULL) member_ = new ::bgs::protocol::channel::v2::CreateMemberOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.CreateChannelOptions.member)
  return member_;
}
