// bgs::protocol::channel::v2::UniqueChannelType::New, as protoc wrote it in channel_types.pb.cc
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
static UniqueChannelType* UniqueChannelType_default_instance_;   // 0x0000000141E0FA00
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::UniqueChannelType::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  program_ = 0u;
  channel_type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::UniqueChannelType::UniqueChannelType()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.UniqueChannelType)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::UniqueChannelType::SharedDtor() {
  if (channel_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete channel_type_;
  }
  if (this != UniqueChannelType_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::UniqueChannelType::~UniqueChannelType() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.UniqueChannelType)
  SharedDtor();
}

// 0x000000014119D630
bgs::protocol::channel::v2::UniqueChannelType* bgs::protocol::channel::v2::UniqueChannelType::New() const {
  return new UniqueChannelType;
}
