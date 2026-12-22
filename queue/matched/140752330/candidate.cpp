// Blizzard::Telemetry::Fenway::Client::UISettings::~UISettings, as protoc wrote it in settings_game_ui.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_ui.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::UISettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::UISettings::~UISettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.UISettings)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::UISettings::UISettings() {}

// 0x0000000140752330 thunk vdtor:Blizzard::Telemetry::Fenway::Client::UISettings
