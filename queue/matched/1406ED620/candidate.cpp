// Blizzard::Telemetry::Fenway::Client::AttackerState::mutable_inventory_state, as protoc wrote it in common_attacker_state.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_AttackerState_inventory_state
#include "common_attacker_state.pb.h"
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::InventoryState::SharedCtor() {
  _cached_size_ = 0;
  gold_carried_ = GOOGLE_ULONGLONG(0);
  gold_bank_ = GOOGLE_ULONGLONG(0);
  charm_count_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::InventoryState::InventoryState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.InventoryState)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::InventoryState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::InventoryState::~InventoryState() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.InventoryState)
  SharedDtor();
}

// 0x00000001406ED620
::Blizzard::Telemetry::Fenway::Client::InventoryState* Blizzard::Telemetry::Fenway::Client::AttackerState::mutable_inventory_state() {
  set_has_inventory_state();
  if (inventory_state_ == NULL) inventory_state_ = new ::Blizzard::Telemetry::Fenway::Client::InventoryState;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.AttackerState.inventory_state)
  return inventory_state_;
}
