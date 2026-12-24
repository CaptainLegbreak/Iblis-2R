// bgs::protocol::channel::v2::UpdateMemberStateOptions::New, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static UpdateMemberStateOptions* UpdateMemberStateOptions_default_instance_;   // 0x0000000141E10530
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::UpdateMemberStateOptions::SharedCtor() {
  _cached_size_ = 0;
  member_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::UpdateMemberStateOptions::UpdateMemberStateOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.UpdateMemberStateOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::UpdateMemberStateOptions::SharedDtor() {
  if (this != UpdateMemberStateOptions_default_instance_) {
    delete member_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::UpdateMemberStateOptions::~UpdateMemberStateOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.UpdateMemberStateOptions)
  SharedDtor();
}

// 0x00000001412BBEB0
bgs::protocol::channel::v2::UpdateMemberStateOptions* bgs::protocol::channel::v2::UpdateMemberStateOptions::New() const {
  return new UpdateMemberStateOptions;
}
