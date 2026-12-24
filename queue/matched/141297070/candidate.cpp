// bgs::protocol::channel::v1::SubscriberId::mutable_process, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_SubscriberId_process
#include "bgs/low/pb/client/channel_types.pb.h"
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

// 0x0000000141297070
::bgs::protocol::ProcessId* bgs::protocol::channel::v1::SubscriberId::mutable_process() {
  set_has_process();
  if (process_ == NULL) process_ = new ::bgs::protocol::ProcessId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v1.SubscriberId.process)
  return process_;
}
