// Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_automap_settings, as protoc wrote it in client_game_closed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameClientClosed_automap_settings
#include "client_game_closed.pb.h"
#include "settings_game_automap.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::AutoMapSettings::SharedCtor() {
  _cached_size_ = 0;
  automap_size_ = 0u;
  mini_map_location_ = 0u;
  opacity_fade_mode_ = 0u;
  custom_opacity_ = 0;
  center_when_cleared_ = false;
  show_party_ = false;
  show_names_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::AutoMapSettings::AutoMapSettings()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.AutoMapSettings)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::AutoMapSettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::AutoMapSettings::~AutoMapSettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.AutoMapSettings)
  SharedDtor();
}

// 0x0000000140713840
::Blizzard::Telemetry::Fenway::Client::AutoMapSettings* Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_automap_settings() {
  set_has_automap_settings();
  if (automap_settings_ == NULL) automap_settings_ = new ::Blizzard::Telemetry::Fenway::Client::AutoMapSettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientClosed.automap_settings)
  return automap_settings_;
}
