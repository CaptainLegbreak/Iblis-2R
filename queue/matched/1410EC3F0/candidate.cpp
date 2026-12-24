// bgs::protocol::account::v1::AccountLevelInfo::mutable_opt_ins, as protoc wrote it in account_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_AccountLevelInfo_opt_ins
#include "bgs/low/pb/client/account_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::OptIns::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::OptIns::OptIns()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.OptIns)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::OptIns::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::OptIns::~OptIns() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.OptIns)
  SharedDtor();
}

// 0x00000001410EC3F0
::bgs::protocol::account::v1::OptIns* bgs::protocol::account::v1::AccountLevelInfo::mutable_opt_ins() {
  set_has_opt_ins();
  if (opt_ins_ == NULL) opt_ins_ = new ::bgs::protocol::account::v1::OptIns;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.AccountLevelInfo.opt_ins)
  return opt_ins_;
}
