// bgs::protocol::account::v1::AccountPlatformRestrictionInfo::Clear, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014118D600
void bgs::protocol::account::v1::AccountPlatformRestrictionInfo::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_squelched()) {
      if (squelched_ != NULL) squelched_->::bgs::protocol::account::v1::RestrictionStatus::Clear();
    }
    if (has_legal_country_feature_restrictions_applied()) {
      if (legal_country_feature_restrictions_applied_ != NULL) legal_country_feature_restrictions_applied_->::bgs::protocol::account::v1::RestrictionStatus::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
