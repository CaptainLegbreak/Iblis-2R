// Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::mutable_user_data, as protoc wrote it in network_bgs_login_attempt.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_BGSLoginAttempt_user_data
#include "network_bgs_login_attempt.pb.h"
#include "common_user_data.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static UserData* UserData_default_instance_;   // 0x0000000141CEDC40
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::UserData::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  battlenet_id_ = 0u;
  account_region_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  country_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  preferred_region_ = 0u;
  platform_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  game_account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::UserData::UserData()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.UserData)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::UserData::SharedDtor() {
  if (account_region_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete account_region_;
  }
  if (country_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete country_;
  }
  if (platform_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete platform_name_;
  }
  if (this != UserData_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::UserData::~UserData() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.UserData)
  SharedDtor();
}

// 0x00000001406A2190
::Blizzard::Telemetry::Fenway::Client::UserData* Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::mutable_user_data() {
  set_has_user_data();
  if (user_data_ == NULL) user_data_ = new ::Blizzard::Telemetry::Fenway::Client::UserData;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.BGSLoginAttempt.user_data)
  return user_data_;
}
