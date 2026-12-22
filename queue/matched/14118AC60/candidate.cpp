// bgs::protocol::account::v1::AccountPrivacySetting::New, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x000000014118AC60
bgs::protocol::account::v1::AccountPrivacySetting* bgs::protocol::account::v1::AccountPrivacySetting::New() const {
  return new AccountPrivacySetting;
}
