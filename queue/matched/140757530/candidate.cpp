// Blizzard::Telemetry::Fenway::Client::GameplaySettings::~GameplaySettings, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GameplaySettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GameplaySettings::~GameplaySettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::GameplaySettings::GameplaySettings() {}

// 0x0000000140757530 thunk vdtor:Blizzard::Telemetry::Fenway::Client::GameplaySettings
