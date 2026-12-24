// Blizzard::Telemetry::Fenway::Client::BossKilled::mutable_act_session_details, as protoc wrote it in game_boss_killed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_BossKilled_act_session_details
#include "game_boss_killed.pb.h"
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BossKilled_BossDetails* BossKilled_BossDetails_default_instance_;   // 0x0000000141CEDBA0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  fight_duration_ms_ = GOOGLE_ULONGLONG(0);
  boss_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::BossKilled_BossDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::SharedDtor() {
  if (boss_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete boss_name_;
  }
  if (this != BossKilled_BossDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::~BossKilled_BossDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  SharedDtor();
}

// 0x00000001406BCD50
::Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails* Blizzard::Telemetry::Fenway::Client::BossKilled::mutable_act_session_details() {
  set_has_act_session_details();
  if (act_session_details_ == NULL) act_session_details_ = new ::Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.BossKilled.act_session_details)
  return act_session_details_;
}
