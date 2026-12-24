// bgs::protocol::account::v1::GameSessionUpdateInfo::mutable_cais, as protoc wrote it in account_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameSessionUpdateInfo_cais
#include "bgs/low/pb/client/account_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::CAIS::SharedCtor() {
  _cached_size_ = 0;
  played_minutes_ = 0u;
  rested_minutes_ = 0u;
  last_heard_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::CAIS::CAIS()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.CAIS)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::CAIS::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::CAIS::~CAIS() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.CAIS)
  SharedDtor();
}

// 0x00000001410EC5F0
::bgs::protocol::account::v1::CAIS* bgs::protocol::account::v1::GameSessionUpdateInfo::mutable_cais() {
  set_has_cais();
  if (cais_ == NULL) cais_ = new ::bgs::protocol::account::v1::CAIS;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.GameSessionUpdateInfo.cais)
  return cais_;
}
