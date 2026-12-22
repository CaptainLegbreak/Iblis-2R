// Blizzard::Telemetry::Fenway::Client::AttackerState::~AttackerState, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AttackerState* AttackerState_default_instance_;   // 0x0000000141DDCED8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::AttackerState::SharedDtor() {
  if (attacker_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete attacker_name_;
  }
  if (this != AttackerState_default_instance_) {
    delete skill_state_;
    delete inventory_state_;
    delete unique_bonuses_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::AttackerState::~AttackerState() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.AttackerState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::AttackerState::AttackerState() {}

// 0x000000014075EE60 thunk vdtor:Blizzard::Telemetry::Fenway::Client::AttackerState
