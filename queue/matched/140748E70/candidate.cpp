// Blizzard::Telemetry::Fenway::Client::UserData::Clear, as protoc wrote it in common_user_data.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "common_user_data.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140748E70
void Blizzard::Telemetry::Fenway::Client::UserData::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<UserData*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 63) {
    ZR_(battlenet_id_, preferred_region_);
    if (has_account_region()) {
      if (account_region_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        account_region_->clear();
      }
    }
    if (has_country()) {
      if (country_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        country_->clear();
      }
    }
    if (has_platform_name()) {
      if (platform_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        platform_name_->clear();
      }
    }
    game_account_id_ = GOOGLE_ULONGLONG(0);
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
