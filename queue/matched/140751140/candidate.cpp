// Blizzard::Telemetry::Fenway::Client::AutoMapSettings::New, as protoc wrote it in settings_game_automap.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x0000000140751140
Blizzard::Telemetry::Fenway::Client::AutoMapSettings* Blizzard::Telemetry::Fenway::Client::AutoMapSettings::New() const {
  return new AutoMapSettings;
}
