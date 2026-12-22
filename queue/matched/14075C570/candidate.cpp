// Blizzard::Telemetry::Fenway::Client::InventoryState::~InventoryState, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::InventoryState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::InventoryState::~InventoryState() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.InventoryState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::InventoryState::InventoryState() {}

// 0x000000014075C570 thunk vdtor:Blizzard::Telemetry::Fenway::Client::InventoryState
