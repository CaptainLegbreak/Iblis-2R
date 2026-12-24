// Blizzard::Telemetry::Fenway::Client::AttackerState::mutable_unique_bonuses, as protoc wrote it in common_attacker_state.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_AttackerState_unique_bonuses
#include "common_attacker_state.pb.h"
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::UniqueBonusState::SharedCtor() {
  _cached_size_ = 0;
  aura_enchanted_ = false;
  cursed_ = false;
  cold_enchanted_ = false;
  extra_fast_ = false;
  fire_enchanted_ = false;
  lightning_enchanted_ = false;
  magic_resistant_ = false;
  mana_burn_ = false;
  multi_shot_ = false;
  spectral_hit_ = false;
  stone_skin_ = false;
  extra_strong_ = false;
  teleport_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::UniqueBonusState::UniqueBonusState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::UniqueBonusState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::UniqueBonusState::~UniqueBonusState() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  SharedDtor();
}

// 0x000000014075D3C0
::Blizzard::Telemetry::Fenway::Client::UniqueBonusState* Blizzard::Telemetry::Fenway::Client::AttackerState::mutable_unique_bonuses() {
  set_has_unique_bonuses();
  if (unique_bonuses_ == NULL) unique_bonuses_ = new ::Blizzard::Telemetry::Fenway::Client::UniqueBonusState;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.AttackerState.unique_bonuses)
  return unique_bonuses_;
}
