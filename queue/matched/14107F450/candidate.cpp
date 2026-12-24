// bgs::protocol::channel::v2::SendMessageRequest::mutable_options, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_SendMessageRequest_options
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendMessageOptions* SendMessageOptions_default_instance_;   // 0x0000000141D207B0
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::SendMessageOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  content_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::SendMessageOptions::SendMessageOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.SendMessageOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::SendMessageOptions::SharedDtor() {
  if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete content_;
  }
  if (this != SendMessageOptions_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::SendMessageOptions::~SendMessageOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.SendMessageOptions)
  SharedDtor();
}

// 0x000000014107F450
::bgs::protocol::channel::v2::SendMessageOptions* bgs::protocol::channel::v2::SendMessageRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::channel::v2::SendMessageOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.SendMessageRequest.options)
  return options_;
}
