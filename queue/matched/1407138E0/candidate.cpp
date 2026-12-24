// Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_gameplay_settings, as protoc wrote it in client_game_closed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameClientClosed_gameplay_settings
#include "client_game_closed.pb.h"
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

// 0x00000001407138E0
::Blizzard::Telemetry::Fenway::Client::GameplaySettings* Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_gameplay_settings() {
  set_has_gameplay_settings();
  if (gameplay_settings_ == NULL) gameplay_settings_ = new ::Blizzard::Telemetry::Fenway::Client::GameplaySettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientClosed.gameplay_settings)
  return gameplay_settings_;
}
