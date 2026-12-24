// bgs::protocol::channel::v2::FindChannelOptions::New, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FindChannelOptions* FindChannelOptions_default_instance_;   // 0x0000000141E0FA08
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::FindChannelOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  type_ = NULL;
  identity_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  locale_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::FindChannelOptions::FindChannelOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.FindChannelOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::FindChannelOptions::SharedDtor() {
  if (identity_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete identity_;
  }
  if (this != FindChannelOptions_default_instance_) {
    delete type_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::FindChannelOptions::~FindChannelOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.FindChannelOptions)
  SharedDtor();
}

// 0x00000001411A2610
bgs::protocol::channel::v2::FindChannelOptions* bgs::protocol::channel::v2::FindChannelOptions::New() const {
  return new FindChannelOptions;
}
