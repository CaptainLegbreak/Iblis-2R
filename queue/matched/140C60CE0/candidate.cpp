// bgs::protocol::channel::v2::CreateChannelRequest::mutable_options, as protoc wrote it in channel_service.pb.h
#define IBLIS_KEPT_CreateChannelRequest_options
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140C60CE0
::bgs::protocol::channel::v2::CreateChannelOptions* bgs::protocol::channel::v2::CreateChannelRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::channel::v2::CreateChannelOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.CreateChannelRequest.options)
  return options_;
}
