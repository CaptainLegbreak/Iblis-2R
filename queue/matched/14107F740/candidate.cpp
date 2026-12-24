// bgs::protocol::channel::v2::SendSuggestionRequest::mutable_options, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_SendSuggestionRequest_options
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendSuggestionOptions* SendSuggestionOptions_default_instance_;   // 0x0000000141D207C8
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::SendSuggestionOptions::SharedCtor() {
  _cached_size_ = 0;
  channel_id_ = NULL;
  target_id_ = NULL;
  approval_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::SendSuggestionOptions::SendSuggestionOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.SendSuggestionOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::SendSuggestionOptions::SharedDtor() {
  if (this != SendSuggestionOptions_default_instance_) {
    delete channel_id_;
    delete target_id_;
    delete approval_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::SendSuggestionOptions::~SendSuggestionOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.SendSuggestionOptions)
  SharedDtor();
}

// 0x000000014107F740
::bgs::protocol::channel::v2::SendSuggestionOptions* bgs::protocol::channel::v2::SendSuggestionRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::channel::v2::SendSuggestionOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.SendSuggestionRequest.options)
  return options_;
}
