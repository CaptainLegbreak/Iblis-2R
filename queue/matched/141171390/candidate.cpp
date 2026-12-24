// bgs::protocol::account::v1::AccountInfo::mutable_privacy_setting, as protoc wrote it in account_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_AccountInfo_privacy_setting
#include "bgs/low/pb/client/account_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountPrivacySetting::SharedCtor() {
  _cached_size_ = 0;
  is_using_rid_ = false;
  is_visible_for_view_friends_ = false;
  is_hidden_from_friend_finder_ = false;
  only_allow_friend_whispers_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountPrivacySetting::AccountPrivacySetting()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountPrivacySetting)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountPrivacySetting::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountPrivacySetting::~AccountPrivacySetting() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountPrivacySetting)
  SharedDtor();
}

// 0x0000000141171390
::bgs::protocol::account::v1::AccountPrivacySetting* bgs::protocol::account::v1::AccountInfo::mutable_privacy_setting() {
  set_has_privacy_setting();
  if (privacy_setting_ == NULL) privacy_setting_ = new ::bgs::protocol::account::v1::AccountPrivacySetting;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.AccountInfo.privacy_setting)
  return privacy_setting_;
}
