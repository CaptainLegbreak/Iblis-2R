// bgs::protocol::channel::v2::ActiveChannelDescription::New, as protoc wrote it in channel_types.pb.cc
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
static ActiveChannelDescription* ActiveChannelDescription_default_instance_;   // 0x0000000141E10528
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::ActiveChannelDescription::SharedCtor() {
  _cached_size_ = 0;
  type_ = NULL;
  channel_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ActiveChannelDescription::ActiveChannelDescription()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ActiveChannelDescription)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::ActiveChannelDescription::SharedDtor() {
  if (this != ActiveChannelDescription_default_instance_) {
    delete type_;
    delete channel_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ActiveChannelDescription::~ActiveChannelDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ActiveChannelDescription)
  SharedDtor();
}

// 0x00000001412BC9D0
bgs::protocol::channel::v2::ActiveChannelDescription* bgs::protocol::channel::v2::ActiveChannelDescription::New() const {
  return new ActiveChannelDescription;
}
