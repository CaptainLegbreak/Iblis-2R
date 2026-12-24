// bgs::protocol::channel::v1::ChannelId::mutable_host, as protoc wrote it in channel_id.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ChannelId_host
#include "bgs/low/pb/client/api/client/v1/channel_id.pb.h"
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::ProcessId::SharedCtor() {
  _cached_size_ = 0;
  label_ = 0u;
  epoch_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::ProcessId::ProcessId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.ProcessId)
}

IBLIS_SHDTOR void bgs::protocol::ProcessId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::ProcessId::~ProcessId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ProcessId)
  SharedDtor();
}

// 0x0000000141128AF0
::bgs::protocol::ProcessId* bgs::protocol::channel::v1::ChannelId::mutable_host() {
  set_has_host();
  if (host_ == NULL) host_ = new ::bgs::protocol::ProcessId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v1.ChannelId.host)
  return host_;
}
