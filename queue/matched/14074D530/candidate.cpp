// Blizzard::Telemetry::Fenway::Client::GraphicsSettings::~GraphicsSettings, as protoc wrote it in settings_game_graphics.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GraphicsSettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GraphicsSettings::~GraphicsSettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::GraphicsSettings::GraphicsSettings() {}

// 0x000000014074D530 thunk vdtor:Blizzard::Telemetry::Fenway::Client::GraphicsSettings
