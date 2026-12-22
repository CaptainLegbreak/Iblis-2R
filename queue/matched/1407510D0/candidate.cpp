// Blizzard::Telemetry::Fenway::Client::AutoMapSettings::~AutoMapSettings, as protoc wrote it in settings_game_automap.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_automap.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::AutoMapSettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::AutoMapSettings::~AutoMapSettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.AutoMapSettings)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::AutoMapSettings::AutoMapSettings() {}

// 0x00000001407510D0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::AutoMapSettings
