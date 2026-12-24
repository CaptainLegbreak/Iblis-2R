// Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_accessibility_settings, as protoc wrote it in client_game_closed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameClientClosed_accessibility_settings
#include "client_game_closed.pb.h"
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

// 0x00000001406A3A40
::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings* Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_accessibility_settings() {
  set_has_accessibility_settings();
  if (accessibility_settings_ == NULL) accessibility_settings_ = new ::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientClosed.accessibility_settings)
  return accessibility_settings_;
}
