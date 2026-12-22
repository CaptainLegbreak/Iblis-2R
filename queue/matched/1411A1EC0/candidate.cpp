// bgs::protocol::channel::v2::GetPublicChannelTypesOptions::New, as protoc wrote it in channel_types.pb.cc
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
static GetPublicChannelTypesOptions* GetPublicChannelTypesOptions_default_instance_;   // 0x0000000141E0FA30
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::GetPublicChannelTypesOptions::SharedCtor() {
  _cached_size_ = 0;
  type_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::GetPublicChannelTypesOptions::GetPublicChannelTypesOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.GetPublicChannelTypesOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::GetPublicChannelTypesOptions::SharedDtor() {
  if (this != GetPublicChannelTypesOptions_default_instance_) {
    delete type_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::GetPublicChannelTypesOptions::~GetPublicChannelTypesOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.GetPublicChannelTypesOptions)
  SharedDtor();
}

// 0x00000001411A1EC0
bgs::protocol::channel::v2::GetPublicChannelTypesOptions* bgs::protocol::channel::v2::GetPublicChannelTypesOptions::New() const {
  return new GetPublicChannelTypesOptions;
}
