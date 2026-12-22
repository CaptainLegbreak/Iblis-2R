// Blizzard::Telemetry::Fenway::Client::GraphicsSettings::SerializeWithCachedSizes, as protoc wrote it in settings_game_graphics.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074E160
void Blizzard::Telemetry::Fenway::Client::GraphicsSettings::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  // optional uint32 screen_resolution_width = 1;
  if (has_screen_resolution_width()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->screen_resolution_width(), output);
  }

  // optional uint32 screen_resolution_height = 2;
  if (has_screen_resolution_height()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->screen_resolution_height(), output);
  }

  // optional uint32 game_resolution_width = 3;
  if (has_game_resolution_width()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->game_resolution_width(), output);
  }

  // optional uint32 game_resolution_height = 4;
  if (has_game_resolution_height()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->game_resolution_height(), output);
  }

  // optional uint32 lighting_quality = 5;
  if (has_lighting_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->lighting_quality(), output);
  }

  // optional bool legacy_blended_shadows = 6;
  if (has_legacy_blended_shadows()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->legacy_blended_shadows(), output);
  }

  // optional bool legacy_perspective = 7;
  if (has_legacy_perspective()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->legacy_perspective(), output);
  }

  // optional int32 sd_gamma = 8;
  if (has_sd_gamma()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(8, this->sd_gamma(), output);
  }

  // optional int32 hd_gamma = 9;
  if (has_hd_gamma()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(9, this->hd_gamma(), output);
  }

  // optional int32 contrast = 10;
  if (has_contrast()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(10, this->contrast(), output);
  }

  // optional bool vsync_enabled = 11;
  if (has_vsync_enabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(11, this->vsync_enabled(), output);
  }

  // optional uint32 framerate_cap_mode = 12;
  if (has_framerate_cap_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(12, this->framerate_cap_mode(), output);
  }

  // optional uint32 window_mode = 13;
  if (has_window_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(13, this->window_mode(), output);
  }

  // optional uint32 texture_quality = 14;
  if (has_texture_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(14, this->texture_quality(), output);
  }

  // optional uint32 texture_anisotropy = 15;
  if (has_texture_anisotropy()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(15, this->texture_anisotropy(), output);
  }

  // optional uint32 ambient_occlusion_quality = 16;
  if (has_ambient_occlusion_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(16, this->ambient_occlusion_quality(), output);
  }

  // optional uint32 character_detail_quality = 17;
  if (has_character_detail_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(17, this->character_detail_quality(), output);
  }

  // optional uint32 environment_detail_quality = 18;
  if (has_environment_detail_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(18, this->environment_detail_quality(), output);
  }

  // optional uint32 atmospherics_quality = 19;
  if (has_atmospherics_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(19, this->atmospherics_quality(), output);
  }

  // optional uint32 transparency_quality = 20;
  if (has_transparency_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(20, this->transparency_quality(), output);
  }

  // optional uint32 shadow_quality = 21;
  if (has_shadow_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(21, this->shadow_quality(), output);
  }

  // optional uint32 anti_aliasing_mode = 22;
  if (has_anti_aliasing_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(22, this->anti_aliasing_mode(), output);
  }

  // optional int32 hdr_brightness = 23;
  if (has_hdr_brightness()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(23, this->hdr_brightness(), output);
  }

  // optional bool dynamic_resolution_scaling = 24;
  if (has_dynamic_resolution_scaling()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(24, this->dynamic_resolution_scaling(), output);
  }

  // optional uint32 frame_rate_target = 25;
  if (has_frame_rate_target()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(25, this->frame_rate_target(), output);
  }

  // optional uint32 sharpening_weight = 26;
  if (has_sharpening_weight()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(26, this->sharpening_weight(), output);
  }

  // optional uint32 hdr_max_luminance = 27;
  if (has_hdr_max_luminance()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(27, this->hdr_max_luminance(), output);
  }

  // optional uint32 hdr_contrast = 28;
  if (has_hdr_contrast()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(28, this->hdr_contrast(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
}
