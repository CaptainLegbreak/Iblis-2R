// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::mutable_graphics_settings, as protoc wrote it in performance_decrease_update.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_PerformanceDecreaseUpdate_graphics_settings
#include "performance_decrease_update.pb.h"
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GraphicsSettings::SharedCtor() {
  _cached_size_ = 0;
  screen_resolution_width_ = 0u;
  screen_resolution_height_ = 0u;
  game_resolution_width_ = 0u;
  game_resolution_height_ = 0u;
  lighting_quality_ = 0u;
  legacy_blended_shadows_ = false;
  legacy_perspective_ = false;
  sd_gamma_ = 0;
  hd_gamma_ = 0;
  contrast_ = 0;
  vsync_enabled_ = false;
  framerate_cap_mode_ = 0u;
  window_mode_ = 0u;
  texture_quality_ = 0u;
  texture_anisotropy_ = 0u;
  ambient_occlusion_quality_ = 0u;
  character_detail_quality_ = 0u;
  environment_detail_quality_ = 0u;
  atmospherics_quality_ = 0u;
  transparency_quality_ = 0u;
  shadow_quality_ = 0u;
  anti_aliasing_mode_ = 0u;
  hdr_brightness_ = 0;
  dynamic_resolution_scaling_ = false;
  frame_rate_target_ = 0u;
  sharpening_weight_ = 0u;
  hdr_max_luminance_ = 0u;
  hdr_contrast_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GraphicsSettings::GraphicsSettings()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GraphicsSettings::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GraphicsSettings::~GraphicsSettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  SharedDtor();
}

// 0x0000000140C07450
::Blizzard::Telemetry::Fenway::Client::GraphicsSettings* Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::mutable_graphics_settings() {
  set_has_graphics_settings();
  if (graphics_settings_ == NULL) graphics_settings_ = new ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate.graphics_settings)
  return graphics_settings_;
}
