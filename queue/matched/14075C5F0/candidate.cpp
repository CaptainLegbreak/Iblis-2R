// Blizzard::Telemetry::Fenway::Client::InventoryState::New, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x000000014075C5F0
Blizzard::Telemetry::Fenway::Client::InventoryState* Blizzard::Telemetry::Fenway::Client::InventoryState::New() const {
  return new InventoryState;
}
