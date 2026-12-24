// Blizzard::Telemetry::Fenway::Client::SkillPointUsed::mutable_skill_update_details, as protoc wrote it in game_skill_point_used.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_SkillPointUsed_skill_update_details
#include "game_skill_point_used.pb.h"
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SkillPointUsed_SkillUpdateDetails* SkillPointUsed_SkillUpdateDetails_default_instance_;   // 0x0000000141DEB8C8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SharedCtor() {
  _cached_size_ = 0;
  updated_skill_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SkillPointUsed_SkillUpdateDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SharedDtor() {
  if (this != SkillPointUsed_SkillUpdateDetails_default_instance_) {
    delete updated_skill_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::~SkillPointUsed_SkillUpdateDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails)
  SharedDtor();
}

// 0x0000000140D71070
::Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails* Blizzard::Telemetry::Fenway::Client::SkillPointUsed::mutable_skill_update_details() {
  set_has_skill_update_details();
  if (skill_update_details_ == NULL) skill_update_details_ = new ::Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.skill_update_details)
  return skill_update_details_;
}
