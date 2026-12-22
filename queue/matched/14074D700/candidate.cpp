// Blizzard::Telemetry::Fenway::Client::GraphicsSettings::MergePartialFromCodedStream, as protoc wrote it in settings_game_graphics.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_game_graphics.ltcg.h"

// 0x000000014074D700
bool Blizzard::Telemetry::Fenway::Client::GraphicsSettings::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 screen_resolution_width = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &screen_resolution_width_)));
          set_has_screen_resolution_width();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_screen_resolution_height;
        break;
      }

      // optional uint32 screen_resolution_height = 2;
      case 2: {
        if (tag == 16) {
         parse_screen_resolution_height:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &screen_resolution_height_)));
          set_has_screen_resolution_height();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_game_resolution_width;
        break;
      }

      // optional uint32 game_resolution_width = 3;
      case 3: {
        if (tag == 24) {
         parse_game_resolution_width:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &game_resolution_width_)));
          set_has_game_resolution_width();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_game_resolution_height;
        break;
      }

      // optional uint32 game_resolution_height = 4;
      case 4: {
        if (tag == 32) {
         parse_game_resolution_height:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &game_resolution_height_)));
          set_has_game_resolution_height();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_lighting_quality;
        break;
      }

      // optional uint32 lighting_quality = 5;
      case 5: {
        if (tag == 40) {
         parse_lighting_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &lighting_quality_)));
          set_has_lighting_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_legacy_blended_shadows;
        break;
      }

      // optional bool legacy_blended_shadows = 6;
      case 6: {
        if (tag == 48) {
         parse_legacy_blended_shadows:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &legacy_blended_shadows_)));
          set_has_legacy_blended_shadows();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_legacy_perspective;
        break;
      }

      // optional bool legacy_perspective = 7;
      case 7: {
        if (tag == 56) {
         parse_legacy_perspective:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &legacy_perspective_)));
          set_has_legacy_perspective();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_sd_gamma;
        break;
      }

      // optional int32 sd_gamma = 8;
      case 8: {
        if (tag == 64) {
         parse_sd_gamma:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sd_gamma_)));
          set_has_sd_gamma();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_hd_gamma;
        break;
      }

      // optional int32 hd_gamma = 9;
      case 9: {
        if (tag == 72) {
         parse_hd_gamma:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &hd_gamma_)));
          set_has_hd_gamma();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_contrast;
        break;
      }

      // optional int32 contrast = 10;
      case 10: {
        if (tag == 80) {
         parse_contrast:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &contrast_)));
          set_has_contrast();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_vsync_enabled;
        break;
      }

      // optional bool vsync_enabled = 11;
      case 11: {
        if (tag == 88) {
         parse_vsync_enabled:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &vsync_enabled_)));
          set_has_vsync_enabled();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_framerate_cap_mode;
        break;
      }

      // optional uint32 framerate_cap_mode = 12;
      case 12: {
        if (tag == 96) {
         parse_framerate_cap_mode:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &framerate_cap_mode_)));
          set_has_framerate_cap_mode();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(104)) goto parse_window_mode;
        break;
      }

      // optional uint32 window_mode = 13;
      case 13: {
        if (tag == 104) {
         parse_window_mode:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &window_mode_)));
          set_has_window_mode();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(112)) goto parse_texture_quality;
        break;
      }

      // optional uint32 texture_quality = 14;
      case 14: {
        if (tag == 112) {
         parse_texture_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &texture_quality_)));
          set_has_texture_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(120)) goto parse_texture_anisotropy;
        break;
      }

      // optional uint32 texture_anisotropy = 15;
      case 15: {
        if (tag == 120) {
         parse_texture_anisotropy:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &texture_anisotropy_)));
          set_has_texture_anisotropy();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(128)) goto parse_ambient_occlusion_quality;
        break;
      }

      // optional uint32 ambient_occlusion_quality = 16;
      case 16: {
        if (tag == 128) {
         parse_ambient_occlusion_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &ambient_occlusion_quality_)));
          set_has_ambient_occlusion_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(136)) goto parse_character_detail_quality;
        break;
      }

      // optional uint32 character_detail_quality = 17;
      case 17: {
        if (tag == 136) {
         parse_character_detail_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &character_detail_quality_)));
          set_has_character_detail_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(144)) goto parse_environment_detail_quality;
        break;
      }

      // optional uint32 environment_detail_quality = 18;
      case 18: {
        if (tag == 144) {
         parse_environment_detail_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &environment_detail_quality_)));
          set_has_environment_detail_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(152)) goto parse_atmospherics_quality;
        break;
      }

      // optional uint32 atmospherics_quality = 19;
      case 19: {
        if (tag == 152) {
         parse_atmospherics_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &atmospherics_quality_)));
          set_has_atmospherics_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(160)) goto parse_transparency_quality;
        break;
      }

      // optional uint32 transparency_quality = 20;
      case 20: {
        if (tag == 160) {
         parse_transparency_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &transparency_quality_)));
          set_has_transparency_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(168)) goto parse_shadow_quality;
        break;
      }

      // optional uint32 shadow_quality = 21;
      case 21: {
        if (tag == 168) {
         parse_shadow_quality:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &shadow_quality_)));
          set_has_shadow_quality();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(176)) goto parse_anti_aliasing_mode;
        break;
      }

      // optional uint32 anti_aliasing_mode = 22;
      case 22: {
        if (tag == 176) {
         parse_anti_aliasing_mode:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &anti_aliasing_mode_)));
          set_has_anti_aliasing_mode();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(184)) goto parse_hdr_brightness;
        break;
      }

      // optional int32 hdr_brightness = 23;
      case 23: {
        if (tag == 184) {
         parse_hdr_brightness:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &hdr_brightness_)));
          set_has_hdr_brightness();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(192)) goto parse_dynamic_resolution_scaling;
        break;
      }

      // optional bool dynamic_resolution_scaling = 24;
      case 24: {
        if (tag == 192) {
         parse_dynamic_resolution_scaling:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &dynamic_resolution_scaling_)));
          set_has_dynamic_resolution_scaling();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(200)) goto parse_frame_rate_target;
        break;
      }

      // optional uint32 frame_rate_target = 25;
      case 25: {
        if (tag == 200) {
         parse_frame_rate_target:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &frame_rate_target_)));
          set_has_frame_rate_target();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(208)) goto parse_sharpening_weight;
        break;
      }

      // optional uint32 sharpening_weight = 26;
      case 26: {
        if (tag == 208) {
         parse_sharpening_weight:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &sharpening_weight_)));
          set_has_sharpening_weight();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(216)) goto parse_hdr_max_luminance;
        break;
      }

      // optional uint32 hdr_max_luminance = 27;
      case 27: {
        if (tag == 216) {
         parse_hdr_max_luminance:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &hdr_max_luminance_)));
          set_has_hdr_max_luminance();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(224)) goto parse_hdr_contrast;
        break;
      }

      // optional uint32 hdr_contrast = 28;
      case 28: {
        if (tag == 224) {
         parse_hdr_contrast:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &hdr_contrast_)));
          set_has_hdr_contrast();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.GraphicsSettings)
  return false;
#undef DO_
}
