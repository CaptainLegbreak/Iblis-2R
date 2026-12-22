// Blizzard::Telemetry::Fenway::Client::Skill::~Skill, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::Skill::Skill() {}

// 0x0000000140759620 thunk vdtor:Blizzard::Telemetry::Fenway::Client::Skill
