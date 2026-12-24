// bgs::protocol::whisper::v1::GetWhisperMessagesRequest::mutable_target_id, as protoc wrote it in whisper_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GetWhisperMessagesRequest_target_id
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountId::SharedCtor() {
  _cached_size_ = 0;
  id_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountId::AccountId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountId)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountId::~AccountId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountId)
  SharedDtor();
}

// 0x000000014109B970
::bgs::protocol::account::v1::AccountId* bgs::protocol::whisper::v1::GetWhisperMessagesRequest::mutable_target_id() {
  set_has_target_id();
  if (target_id_ == NULL) target_id_ = new ::bgs::protocol::account::v1::AccountId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.whisper.v1.GetWhisperMessagesRequest.target_id)
  return target_id_;
}
