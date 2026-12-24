// bgs::protocol::channel::v2::GetPublicChannelTypesRequest::mutable_options, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_GetPublicChannelTypesRequest_options
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetPublicChannelTypesOptions* GetPublicChannelTypesOptions_default_instance_;   // 0x0000000141D207A8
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

// 0x000000014107F3C0
::bgs::protocol::channel::v2::GetPublicChannelTypesOptions* bgs::protocol::channel::v2::GetPublicChannelTypesRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::channel::v2::GetPublicChannelTypesOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.GetPublicChannelTypesRequest.options)
  return options_;
}
