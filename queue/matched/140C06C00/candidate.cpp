// Blizzard::Telemetry::Fenway::Client::CompletedRespec::mutable_skill_state, as protoc wrote it in game_completed_respec.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_CompletedRespec_skill_state
#include "game_completed_respec.pb.h"
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::SkillState::SharedCtor() {
  _cached_size_ = 0;
  skill_points_used_ = GOOGLE_ULONGLONG(0);
  skill_points_available_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::SkillState::SkillState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.SkillState)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::SkillState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::SkillState::~SkillState() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.SkillState)
  SharedDtor();
}

// 0x0000000140C06C00
::Blizzard::Telemetry::Fenway::Client::SkillState* Blizzard::Telemetry::Fenway::Client::CompletedRespec::mutable_skill_state() {
  set_has_skill_state();
  if (skill_state_ == NULL) skill_state_ = new ::Blizzard::Telemetry::Fenway::Client::SkillState;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.CompletedRespec.skill_state)
  return skill_state_;
}
