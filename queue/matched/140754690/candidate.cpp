// Blizzard::Telemetry::Fenway::Client::MemoryDetails::~MemoryDetails, as protoc wrote it in settings_system_memory.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::MemoryDetails::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::MemoryDetails::~MemoryDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.MemoryDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::MemoryDetails::MemoryDetails() {}

// 0x0000000140754690 thunk vdtor:Blizzard::Telemetry::Fenway::Client::MemoryDetails
