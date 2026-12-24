// Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_ui_settings, as protoc wrote it in client_game_closed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameClientClosed_ui_settings
#include "client_game_closed.pb.h"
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

// 0x00000001406A3EB0
::Blizzard::Telemetry::Fenway::Client::UISettings* Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_ui_settings() {
  set_has_ui_settings();
  if (ui_settings_ == NULL) ui_settings_ = new ::Blizzard::Telemetry::Fenway::Client::UISettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ui_settings)
  return ui_settings_;
}
