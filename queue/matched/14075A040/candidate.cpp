// Blizzard::Telemetry::Fenway::Client::SkillState::~SkillState, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::SkillState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::SkillState::~SkillState() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.SkillState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::SkillState::SkillState() {}

// 0x000000014075A040 thunk vdtor:Blizzard::Telemetry::Fenway::Client::SkillState
