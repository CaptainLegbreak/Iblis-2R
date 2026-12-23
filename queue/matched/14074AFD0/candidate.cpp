// Blizzard::Telemetry::Fenway::Client::AudioSettings::SerializeWithCachedSizesToArray, as protoc wrote it in settings_game_audio.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#include "settings_game_audio.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074AFD0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::AudioSettings::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.AudioSettings)
  // optional int32 sound_volume = 1;
  if (has_sound_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(1, this->sound_volume(), target);
  }

  // optional int32 music_volume = 2;
  if (has_music_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(2, this->music_volume(), target);
  }

  // optional int32 npc_speech_mode = 3;
  if (has_npc_speech_mode()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(3, this->npc_speech_mode(), target);
  }

  // optional string language = 4;
  if (has_language()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->language(), target);
  }

  // optional uint32 advanced_audio_preset = 5;
  if (has_advanced_audio_preset()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(5, this->advanced_audio_preset(), target);
  }

  // optional int32 vo_volume = 6;
  if (has_vo_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(6, this->vo_volume(), target);
  }

  // optional int32 sfx_master_volume = 7;
  if (has_sfx_master_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(7, this->sfx_master_volume(), target);
  }

  // optional int32 sfx_ui_volume = 8;
  if (has_sfx_ui_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(8, this->sfx_ui_volume(), target);
  }

  // optional int32 sfx_items_volume = 9;
  if (has_sfx_items_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(9, this->sfx_items_volume(), target);
  }

  // optional int32 sfx_monster_volume = 10;
  if (has_sfx_monster_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(10, this->sfx_monster_volume(), target);
  }

  // optional int32 sfx_player_skills_volume = 11;
  if (has_sfx_player_skills_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(11, this->sfx_player_skills_volume(), target);
  }

  // optional int32 sfx_ambient_master_volume = 12;
  if (has_sfx_ambient_master_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(12, this->sfx_ambient_master_volume(), target);
  }

  // optional int32 sfx_ambient_footsteps_volume = 13;
  if (has_sfx_ambient_footsteps_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(13, this->sfx_ambient_footsteps_volume(), target);
  }

  // optional int32 sfx_ambient_foley_volume = 14;
  if (has_sfx_ambient_foley_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(14, this->sfx_ambient_foley_volume(), target);
  }

  // optional int32 sfx_ambient_objects_volume = 15;
  if (has_sfx_ambient_objects_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(15, this->sfx_ambient_objects_volume(), target);
  }

  // optional int32 sfx_ambient_environment_volume = 16;
  if (has_sfx_ambient_environment_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(16, this->sfx_ambient_environment_volume(), target);
  }

  // optional int32 sfx_combat_master_volume = 17;
  if (has_sfx_combat_master_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(17, this->sfx_combat_master_volume(), target);
  }

  // optional int32 sfx_combat_impacts_volume = 18;
  if (has_sfx_combat_impacts_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(18, this->sfx_combat_impacts_volume(), target);
  }

  // optional int32 sfx_combat_weapon_volume = 19;
  if (has_sfx_combat_weapon_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(19, this->sfx_combat_weapon_volume(), target);
  }

  // optional int32 sfx_combat_gore_volume = 20;
  if (has_sfx_combat_gore_volume()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(20, this->sfx_combat_gore_volume(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.AudioSettings)
  return target;
}
