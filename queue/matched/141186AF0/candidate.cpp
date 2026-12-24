// bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::mutable_restriction_info, as protoc wrote it in account_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_GetAccountPlatformRestrictionsResponse_restriction_info
#include "bgs/low/pb/client/account_service.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AccountPlatformRestrictionInfo* AccountPlatformRestrictionInfo_default_instance_;   // 0x0000000141D206C8
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountPlatformRestrictionInfo::SharedCtor() {
  _cached_size_ = 0;
  squelched_ = NULL;
  legal_country_feature_restrictions_applied_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountPlatformRestrictionInfo::AccountPlatformRestrictionInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountPlatformRestrictionInfo)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountPlatformRestrictionInfo::SharedDtor() {
  if (this != AccountPlatformRestrictionInfo_default_instance_) {
    delete squelched_;
    delete legal_country_feature_restrictions_applied_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountPlatformRestrictionInfo::~AccountPlatformRestrictionInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountPlatformRestrictionInfo)
  SharedDtor();
}

// 0x0000000141186AF0
::bgs::protocol::account::v1::AccountPlatformRestrictionInfo* bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::mutable_restriction_info() {
  set_has_restriction_info();
  if (restriction_info_ == NULL) restriction_info_ = new ::bgs::protocol::account::v1::AccountPlatformRestrictionInfo;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.GetAccountPlatformRestrictionsResponse.restriction_info)
  return restriction_info_;
}
