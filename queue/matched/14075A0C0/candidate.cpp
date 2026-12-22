// Blizzard::Telemetry::Fenway::Client::SkillState::New, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x000000014075A0C0
Blizzard::Telemetry::Fenway::Client::SkillState* Blizzard::Telemetry::Fenway::Client::SkillState::New() const {
  return new SkillState;
}
