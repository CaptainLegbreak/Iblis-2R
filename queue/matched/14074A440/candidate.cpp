// Blizzard::Telemetry::Fenway::Client::AudioSettings::MergePartialFromCodedStream, as protoc wrote it in settings_game_audio.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_audio.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_game_audio.ltcg.h"

// 0x000000014074A440
bool Blizzard::Telemetry::Fenway::Client::AudioSettings::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.AudioSettings)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional int32 sound_volume = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sound_volume_)));
          set_has_sound_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_music_volume;
        break;
      }

      // optional int32 music_volume = 2;
      case 2: {
        if (tag == 16) {
         parse_music_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &music_volume_)));
          set_has_music_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_npc_speech_mode;
        break;
      }

      // optional int32 npc_speech_mode = 3;
      case 3: {
        if (tag == 24) {
         parse_npc_speech_mode:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &npc_speech_mode_)));
          set_has_npc_speech_mode();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_language;
        break;
      }

      // optional string language = 4;
      case 4: {
        if (tag == 34) {
         parse_language:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_language()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->language(), ::google::protobuf::internal::WireFormat::PARSE, "language"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_advanced_audio_preset;
        break;
      }

      // optional uint32 advanced_audio_preset = 5;
      case 5: {
        if (tag == 40) {
         parse_advanced_audio_preset:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &advanced_audio_preset_)));
          set_has_advanced_audio_preset();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_vo_volume;
        break;
      }

      // optional int32 vo_volume = 6;
      case 6: {
        if (tag == 48) {
         parse_vo_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &vo_volume_)));
          set_has_vo_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_sfx_master_volume;
        break;
      }

      // optional int32 sfx_master_volume = 7;
      case 7: {
        if (tag == 56) {
         parse_sfx_master_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_master_volume_)));
          set_has_sfx_master_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_sfx_ui_volume;
        break;
      }

      // optional int32 sfx_ui_volume = 8;
      case 8: {
        if (tag == 64) {
         parse_sfx_ui_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_ui_volume_)));
          set_has_sfx_ui_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_sfx_items_volume;
        break;
      }

      // optional int32 sfx_items_volume = 9;
      case 9: {
        if (tag == 72) {
         parse_sfx_items_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_items_volume_)));
          set_has_sfx_items_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_sfx_monster_volume;
        break;
      }

      // optional int32 sfx_monster_volume = 10;
      case 10: {
        if (tag == 80) {
         parse_sfx_monster_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_monster_volume_)));
          set_has_sfx_monster_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_sfx_player_skills_volume;
        break;
      }

      // optional int32 sfx_player_skills_volume = 11;
      case 11: {
        if (tag == 88) {
         parse_sfx_player_skills_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_player_skills_volume_)));
          set_has_sfx_player_skills_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_sfx_ambient_master_volume;
        break;
      }

      // optional int32 sfx_ambient_master_volume = 12;
      case 12: {
        if (tag == 96) {
         parse_sfx_ambient_master_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_ambient_master_volume_)));
          set_has_sfx_ambient_master_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(104)) goto parse_sfx_ambient_footsteps_volume;
        break;
      }

      // optional int32 sfx_ambient_footsteps_volume = 13;
      case 13: {
        if (tag == 104) {
         parse_sfx_ambient_footsteps_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_ambient_footsteps_volume_)));
          set_has_sfx_ambient_footsteps_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(112)) goto parse_sfx_ambient_foley_volume;
        break;
      }

      // optional int32 sfx_ambient_foley_volume = 14;
      case 14: {
        if (tag == 112) {
         parse_sfx_ambient_foley_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_ambient_foley_volume_)));
          set_has_sfx_ambient_foley_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(120)) goto parse_sfx_ambient_objects_volume;
        break;
      }

      // optional int32 sfx_ambient_objects_volume = 15;
      case 15: {
        if (tag == 120) {
         parse_sfx_ambient_objects_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_ambient_objects_volume_)));
          set_has_sfx_ambient_objects_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(128)) goto parse_sfx_ambient_environment_volume;
        break;
      }

      // optional int32 sfx_ambient_environment_volume = 16;
      case 16: {
        if (tag == 128) {
         parse_sfx_ambient_environment_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_ambient_environment_volume_)));
          set_has_sfx_ambient_environment_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(136)) goto parse_sfx_combat_master_volume;
        break;
      }

      // optional int32 sfx_combat_master_volume = 17;
      case 17: {
        if (tag == 136) {
         parse_sfx_combat_master_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_combat_master_volume_)));
          set_has_sfx_combat_master_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(144)) goto parse_sfx_combat_impacts_volume;
        break;
      }

      // optional int32 sfx_combat_impacts_volume = 18;
      case 18: {
        if (tag == 144) {
         parse_sfx_combat_impacts_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_combat_impacts_volume_)));
          set_has_sfx_combat_impacts_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(152)) goto parse_sfx_combat_weapon_volume;
        break;
      }

      // optional int32 sfx_combat_weapon_volume = 19;
      case 19: {
        if (tag == 152) {
         parse_sfx_combat_weapon_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_combat_weapon_volume_)));
          set_has_sfx_combat_weapon_volume();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(160)) goto parse_sfx_combat_gore_volume;
        break;
      }

      // optional int32 sfx_combat_gore_volume = 20;
      case 20: {
        if (tag == 160) {
         parse_sfx_combat_gore_volume:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int32, ::google::protobuf::internal::WireFormatLite::TYPE_INT32>(
                 input, &sfx_combat_gore_volume_)));
          set_has_sfx_combat_gore_volume();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.AudioSettings)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.AudioSettings)
  return false;
#undef DO_
}
