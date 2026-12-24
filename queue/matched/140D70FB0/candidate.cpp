// Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::mutable_updated_skill, as protoc wrote it in game_skill_point_used.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_SkillPointUsed_SkillUpdateDetails_updated_skill
#include "game_skill_point_used.pb.h"
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Skill* Skill_default_instance_;   // 0x0000000141DDCEB8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::Skill::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  skill_type_ = 0;
  skill_level_ = GOOGLE_LONGLONG(0);
  skill_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::Skill::Skill()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.Skill)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::Skill::SharedDtor() {
  if (skill_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete skill_name_;
  }
  if (this != Skill_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::Skill::~Skill() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.Skill)
  SharedDtor();
}

// 0x0000000140D70FB0
::Blizzard::Telemetry::Fenway::Client::Skill* Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::mutable_updated_skill() {
  set_has_updated_skill();
  if (updated_skill_ == NULL) updated_skill_ = new ::Blizzard::Telemetry::Fenway::Client::Skill;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails.updated_skill)
  return updated_skill_;
}
