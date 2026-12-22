// Blizzard::Telemetry::Fenway::Client::GraphicsSettings::ByteSize, as protoc wrote it in settings_game_graphics.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074EA10
int Blizzard::Telemetry::Fenway::Client::GraphicsSettings::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 screen_resolution_width = 1;
    if (has_screen_resolution_width()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->screen_resolution_width());
    }

    // optional uint32 screen_resolution_height = 2;
    if (has_screen_resolution_height()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->screen_resolution_height());
    }

    // optional uint32 game_resolution_width = 3;
    if (has_game_resolution_width()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->game_resolution_width());
    }

    // optional uint32 game_resolution_height = 4;
    if (has_game_resolution_height()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->game_resolution_height());
    }

    // optional uint32 lighting_quality = 5;
    if (has_lighting_quality()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->lighting_quality());
    }

    // optional bool legacy_blended_shadows = 6;
    if (has_legacy_blended_shadows()) {
      total_size += 1 + 1;
    }

    // optional bool legacy_perspective = 7;
    if (has_legacy_perspective()) {
      total_size += 1 + 1;
    }

    // optional int32 sd_gamma = 8;
    if (has_sd_gamma()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sd_gamma());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional int32 hd_gamma = 9;
    if (has_hd_gamma()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->hd_gamma());
    }

    // optional int32 contrast = 10;
    if (has_contrast()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->contrast());
    }

    // optional bool vsync_enabled = 11;
    if (has_vsync_enabled()) {
      total_size += 1 + 1;
    }

    // optional uint32 framerate_cap_mode = 12;
    if (has_framerate_cap_mode()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->framerate_cap_mode());
    }

    // optional uint32 window_mode = 13;
    if (has_window_mode()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->window_mode());
    }

    // optional uint32 texture_quality = 14;
    if (has_texture_quality()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->texture_quality());
    }

    // optional uint32 texture_anisotropy = 15;
    if (has_texture_anisotropy()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->texture_anisotropy());
    }

    // optional uint32 ambient_occlusion_quality = 16;
    if (has_ambient_occlusion_quality()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->ambient_occlusion_quality());
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional uint32 character_detail_quality = 17;
    if (has_character_detail_quality()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->character_detail_quality());
    }

    // optional uint32 environment_detail_quality = 18;
    if (has_environment_detail_quality()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->environment_detail_quality());
    }

    // optional uint32 atmospherics_quality = 19;
    if (has_atmospherics_quality()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->atmospherics_quality());
    }

    // optional uint32 transparency_quality = 20;
    if (has_transparency_quality()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->transparency_quality());
    }

    // optional uint32 shadow_quality = 21;
    if (has_shadow_quality()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->shadow_quality());
    }

    // optional uint32 anti_aliasing_mode = 22;
    if (has_anti_aliasing_mode()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->anti_aliasing_mode());
    }

    // optional int32 hdr_brightness = 23;
    if (has_hdr_brightness()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->hdr_brightness());
    }

    // optional bool dynamic_resolution_scaling = 24;
    if (has_dynamic_resolution_scaling()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[24 / 32] & (0xffu << (24 % 32))) {
    // optional uint32 frame_rate_target = 25;
    if (has_frame_rate_target()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->frame_rate_target());
    }

    // optional uint32 sharpening_weight = 26;
    if (has_sharpening_weight()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->sharpening_weight());
    }

    // optional uint32 hdr_max_luminance = 27;
    if (has_hdr_max_luminance()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->hdr_max_luminance());
    }

    // optional uint32 hdr_contrast = 28;
    if (has_hdr_contrast()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->hdr_contrast());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
