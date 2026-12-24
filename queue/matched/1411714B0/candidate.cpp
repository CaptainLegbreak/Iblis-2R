// bgs::protocol::account::v1::AccountPlatformRestrictionInfo::mutable_legal_country_feature_restrictions_applied, as protoc wrote it in account_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_AccountPlatformRestrictionInfo_legal_country_feature_restrictions_applied
#include "bgs/low/pb/client/account_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::RestrictionStatus::SharedCtor() {
  _cached_size_ = 0;
  active_ = false;
  expiration_us_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::RestrictionStatus::RestrictionStatus()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.RestrictionStatus)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::RestrictionStatus::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::RestrictionStatus::~RestrictionStatus() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.RestrictionStatus)
  SharedDtor();
}

// 0x00000001411714B0
::bgs::protocol::account::v1::RestrictionStatus* bgs::protocol::account::v1::AccountPlatformRestrictionInfo::mutable_legal_country_feature_restrictions_applied() {
  set_has_legal_country_feature_restrictions_applied();
  if (legal_country_feature_restrictions_applied_ == NULL) legal_country_feature_restrictions_applied_ = new ::bgs::protocol::account::v1::RestrictionStatus;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.AccountPlatformRestrictionInfo.legal_country_feature_restrictions_applied)
  return legal_country_feature_restrictions_applied_;
}
