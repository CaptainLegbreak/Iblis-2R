// Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::~SkillPointUsed_SkillUpdateDetails, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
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

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SharedDtor() {
  if (this != SkillPointUsed_SkillUpdateDetails_default_instance_) {
    delete updated_skill_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::~SkillPointUsed_SkillUpdateDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SkillPointUsed_SkillUpdateDetails() {}

// 0x0000000140D719F0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails
