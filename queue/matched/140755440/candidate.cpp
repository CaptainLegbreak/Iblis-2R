// Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::MergePartialFromCodedStream, as protoc wrote it in settings_game_accessibility.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_game_accessibility.ltcg.h"

// 0x0000000140755440
bool Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool low_vision_mode_enabled = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &low_vision_mode_enabled_)));
          set_has_low_vision_mode_enabled();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_color_blind_mode;
        break;
      }

      // optional uint32 color_blind_mode = 2;
      case 2: {
        if (tag == 16) {
         parse_color_blind_mode:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &color_blind_mode_)));
          set_has_color_blind_mode();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_subtitles_enabled;
        break;
      }

      // optional bool subtitles_enabled = 3;
      case 3: {
        if (tag == 24) {
         parse_subtitles_enabled:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &subtitles_enabled_)));
          set_has_subtitles_enabled();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_npc_greetings_subtitles_enabled;
        break;
      }

      // optional bool npc_greetings_subtitles_enabled = 4;
      case 4: {
        if (tag == 32) {
         parse_npc_greetings_subtitles_enabled:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &npc_greetings_subtitles_enabled_)));
          set_has_npc_greetings_subtitles_enabled();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_color_blind_strength;
        break;
      }

      // optional uint32 color_blind_strength = 5;
      case 5: {
        if (tag == 40) {
         parse_color_blind_strength:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &color_blind_strength_)));
          set_has_color_blind_strength();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
  return false;
#undef DO_
}
