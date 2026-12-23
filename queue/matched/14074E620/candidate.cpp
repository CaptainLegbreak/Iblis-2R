// Blizzard::Telemetry::Fenway::Client::GraphicsSettings::SerializeWithCachedSizesToArray, as protoc wrote it in settings_game_graphics.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_game_graphics.ltcg.h"

// 0x000000014074E620
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GraphicsSettings::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  // optional uint32 screen_resolution_width = 1;
  if (has_screen_resolution_width()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->screen_resolution_width(), target);
  }

  // optional uint32 screen_resolution_height = 2;
  if (has_screen_resolution_height()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->screen_resolution_height(), target);
  }

  // optional uint32 game_resolution_width = 3;
  if (has_game_resolution_width()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->game_resolution_width(), target);
  }

  // optional uint32 game_resolution_height = 4;
  if (has_game_resolution_height()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->game_resolution_height(), target);
  }

  // optional uint32 lighting_quality = 5;
  if (has_lighting_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(5, this->lighting_quality(), target);
  }

  // optional bool legacy_blended_shadows = 6;
  if (has_legacy_blended_shadows()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->legacy_blended_shadows(), target);
  }

  // optional bool legacy_perspective = 7;
  if (has_legacy_perspective()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->legacy_perspective(), target);
  }

  // optional int32 sd_gamma = 8;
  if (has_sd_gamma()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(8, this->sd_gamma(), target);
  }

  // optional int32 hd_gamma = 9;
  if (has_hd_gamma()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(9, this->hd_gamma(), target);
  }

  // optional int32 contrast = 10;
  if (has_contrast()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(10, this->contrast(), target);
  }

  // optional bool vsync_enabled = 11;
  if (has_vsync_enabled()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->vsync_enabled(), target);
  }

  // optional uint32 framerate_cap_mode = 12;
  if (has_framerate_cap_mode()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(12, this->framerate_cap_mode(), target);
  }

  // optional uint32 window_mode = 13;
  if (has_window_mode()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(13, this->window_mode(), target);
  }

  // optional uint32 texture_quality = 14;
  if (has_texture_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(14, this->texture_quality(), target);
  }

  // optional uint32 texture_anisotropy = 15;
  if (has_texture_anisotropy()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(15, this->texture_anisotropy(), target);
  }

  // optional uint32 ambient_occlusion_quality = 16;
  if (has_ambient_occlusion_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(16, this->ambient_occlusion_quality(), target);
  }

  // optional uint32 character_detail_quality = 17;
  if (has_character_detail_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(17, this->character_detail_quality(), target);
  }

  // optional uint32 environment_detail_quality = 18;
  if (has_environment_detail_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(18, this->environment_detail_quality(), target);
  }

  // optional uint32 atmospherics_quality = 19;
  if (has_atmospherics_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(19, this->atmospherics_quality(), target);
  }

  // optional uint32 transparency_quality = 20;
  if (has_transparency_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(20, this->transparency_quality(), target);
  }

  // optional uint32 shadow_quality = 21;
  if (has_shadow_quality()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(21, this->shadow_quality(), target);
  }

  // optional uint32 anti_aliasing_mode = 22;
  if (has_anti_aliasing_mode()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(22, this->anti_aliasing_mode(), target);
  }

  // optional int32 hdr_brightness = 23;
  if (has_hdr_brightness()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(23, this->hdr_brightness(), target);
  }

  // optional bool dynamic_resolution_scaling = 24;
  if (has_dynamic_resolution_scaling()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(24, this->dynamic_resolution_scaling(), target);
  }

  // optional uint32 frame_rate_target = 25;
  if (has_frame_rate_target()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(25, this->frame_rate_target(), target);
  }

  // optional uint32 sharpening_weight = 26;
  if (has_sharpening_weight()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(26, this->sharpening_weight(), target);
  }

  // optional uint32 hdr_max_luminance = 27;
  if (has_hdr_max_luminance()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(27, this->hdr_max_luminance(), target);
  }

  // optional uint32 hdr_contrast = 28;
  if (has_hdr_contrast()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(28, this->hdr_contrast(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  return target;
}
