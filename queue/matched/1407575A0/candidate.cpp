// Blizzard::Telemetry::Fenway::Client::GameplaySettings::New, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GameplaySettings::SharedCtor() {
  _cached_size_ = 0;
  auto_collect_gold_ = false;
  combat_feedback_text_ = false;
  selected_default_key_bindings_ = 0u;
  item_drop_spacing_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GameplaySettings::GameplaySettings()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GameplaySettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GameplaySettings::~GameplaySettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  SharedDtor();
}

// 0x00000001407575A0
Blizzard::Telemetry::Fenway::Client::GameplaySettings* Blizzard::Telemetry::Fenway::Client::GameplaySettings::New() const {
  return new GameplaySettings;
}
