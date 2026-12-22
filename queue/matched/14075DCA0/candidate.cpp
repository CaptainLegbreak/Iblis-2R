// Blizzard::Telemetry::Fenway::Client::UniqueBonusState::~UniqueBonusState, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::UniqueBonusState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::UniqueBonusState::~UniqueBonusState() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::UniqueBonusState::UniqueBonusState() {}

// 0x000000014075DCA0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::UniqueBonusState
