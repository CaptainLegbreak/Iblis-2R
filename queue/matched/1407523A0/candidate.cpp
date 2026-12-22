// Blizzard::Telemetry::Fenway::Client::UISettings::New, as protoc wrote it in settings_game_ui.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_ui.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::UISettings::SharedCtor() {
  _cached_size_ = 0;
  skill_ammo_feedback_enabled_ = false;
  controller_cursor_sensitivity_ = 0;
  secondary_weapons_unique_bindings_enabled_ = false;
  chat_font_size_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::UISettings::UISettings()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.UISettings)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::UISettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::UISettings::~UISettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.UISettings)
  SharedDtor();
}

// 0x00000001407523A0
Blizzard::Telemetry::Fenway::Client::UISettings* Blizzard::Telemetry::Fenway::Client::UISettings::New() const {
  return new UISettings;
}
