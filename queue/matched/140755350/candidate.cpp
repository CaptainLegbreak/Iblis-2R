// Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::New, as protoc wrote it in settings_game_accessibility.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::SharedCtor() {
  _cached_size_ = 0;
  low_vision_mode_enabled_ = false;
  color_blind_mode_ = 0u;
  subtitles_enabled_ = false;
  npc_greetings_subtitles_enabled_ = false;
  color_blind_strength_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::AccessibilitySettings()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::~AccessibilitySettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
  SharedDtor();
}

// 0x0000000140755350
Blizzard::Telemetry::Fenway::Client::AccessibilitySettings* Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::New() const {
  return new AccessibilitySettings;
}
