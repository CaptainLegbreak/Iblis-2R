// Blizzard::Telemetry::Fenway::Client::AudioSettings::SerializeWithCachedSizes, as protoc wrote it in settings_game_audio.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_audio.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074ABB0
void Blizzard::Telemetry::Fenway::Client::AudioSettings::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.AudioSettings)
  // optional int32 sound_volume = 1;
  if (has_sound_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(1, this->sound_volume(), output);
  }

  // optional int32 music_volume = 2;
  if (has_music_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(2, this->music_volume(), output);
  }

  // optional int32 npc_speech_mode = 3;
  if (has_npc_speech_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(3, this->npc_speech_mode(), output);
  }

  // optional string language = 4;
  if (has_language()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->language(), output);
  }

  // optional uint32 advanced_audio_preset = 5;
  if (has_advanced_audio_preset()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->advanced_audio_preset(), output);
  }

  // optional int32 vo_volume = 6;
  if (has_vo_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(6, this->vo_volume(), output);
  }

  // optional int32 sfx_master_volume = 7;
  if (has_sfx_master_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(7, this->sfx_master_volume(), output);
  }

  // optional int32 sfx_ui_volume = 8;
  if (has_sfx_ui_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(8, this->sfx_ui_volume(), output);
  }

  // optional int32 sfx_items_volume = 9;
  if (has_sfx_items_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(9, this->sfx_items_volume(), output);
  }

  // optional int32 sfx_monster_volume = 10;
  if (has_sfx_monster_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(10, this->sfx_monster_volume(), output);
  }

  // optional int32 sfx_player_skills_volume = 11;
  if (has_sfx_player_skills_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(11, this->sfx_player_skills_volume(), output);
  }

  // optional int32 sfx_ambient_master_volume = 12;
  if (has_sfx_ambient_master_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(12, this->sfx_ambient_master_volume(), output);
  }

  // optional int32 sfx_ambient_footsteps_volume = 13;
  if (has_sfx_ambient_footsteps_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(13, this->sfx_ambient_footsteps_volume(), output);
  }

  // optional int32 sfx_ambient_foley_volume = 14;
  if (has_sfx_ambient_foley_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(14, this->sfx_ambient_foley_volume(), output);
  }

  // optional int32 sfx_ambient_objects_volume = 15;
  if (has_sfx_ambient_objects_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(15, this->sfx_ambient_objects_volume(), output);
  }

  // optional int32 sfx_ambient_environment_volume = 16;
  if (has_sfx_ambient_environment_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(16, this->sfx_ambient_environment_volume(), output);
  }

  // optional int32 sfx_combat_master_volume = 17;
  if (has_sfx_combat_master_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(17, this->sfx_combat_master_volume(), output);
  }

  // optional int32 sfx_combat_impacts_volume = 18;
  if (has_sfx_combat_impacts_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(18, this->sfx_combat_impacts_volume(), output);
  }

  // optional int32 sfx_combat_weapon_volume = 19;
  if (has_sfx_combat_weapon_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(19, this->sfx_combat_weapon_volume(), output);
  }

  // optional int32 sfx_combat_gore_volume = 20;
  if (has_sfx_combat_gore_volume()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(20, this->sfx_combat_gore_volume(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.AudioSettings)
}
