// bgs::protocol::channel::v2::KickRequest::mutable_target_id, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_KickRequest_target_id
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::GameAccountHandle::SharedCtor() {
  _cached_size_ = 0;
  id_ = 0u;
  program_ = 0u;
  region_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameAccountHandle::GameAccountHandle()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameAccountHandle)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameAccountHandle::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameAccountHandle::~GameAccountHandle() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameAccountHandle)
  SharedDtor();
}

// 0x000000014107F2A0
::bgs::protocol::account::v1::GameAccountHandle* bgs::protocol::channel::v2::KickRequest::mutable_target_id() {
  set_has_target_id();
  if (target_id_ == NULL) target_id_ = new ::bgs::protocol::account::v1::GameAccountHandle;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.KickRequest.target_id)
  return target_id_;
}
