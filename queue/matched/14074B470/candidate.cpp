// Blizzard::Telemetry::Fenway::Client::AudioSettings::ByteSize, as protoc wrote it in settings_game_audio.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_audio.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074B470
int Blizzard::Telemetry::Fenway::Client::AudioSettings::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32 sound_volume = 1;
    if (has_sound_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sound_volume());
    }

    // optional int32 music_volume = 2;
    if (has_music_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->music_volume());
    }

    // optional int32 npc_speech_mode = 3;
    if (has_npc_speech_mode()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->npc_speech_mode());
    }

    // optional string language = 4;
    if (has_language()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->language());
    }

    // optional uint32 advanced_audio_preset = 5;
    if (has_advanced_audio_preset()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->advanced_audio_preset());
    }

    // optional int32 vo_volume = 6;
    if (has_vo_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->vo_volume());
    }

    // optional int32 sfx_master_volume = 7;
    if (has_sfx_master_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_master_volume());
    }

    // optional int32 sfx_ui_volume = 8;
    if (has_sfx_ui_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_ui_volume());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional int32 sfx_items_volume = 9;
    if (has_sfx_items_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_items_volume());
    }

    // optional int32 sfx_monster_volume = 10;
    if (has_sfx_monster_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_monster_volume());
    }

    // optional int32 sfx_player_skills_volume = 11;
    if (has_sfx_player_skills_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_player_skills_volume());
    }

    // optional int32 sfx_ambient_master_volume = 12;
    if (has_sfx_ambient_master_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_ambient_master_volume());
    }

    // optional int32 sfx_ambient_footsteps_volume = 13;
    if (has_sfx_ambient_footsteps_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_ambient_footsteps_volume());
    }

    // optional int32 sfx_ambient_foley_volume = 14;
    if (has_sfx_ambient_foley_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_ambient_foley_volume());
    }

    // optional int32 sfx_ambient_objects_volume = 15;
    if (has_sfx_ambient_objects_volume()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_ambient_objects_volume());
    }

    // optional int32 sfx_ambient_environment_volume = 16;
    if (has_sfx_ambient_environment_volume()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_ambient_environment_volume());
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional int32 sfx_combat_master_volume = 17;
    if (has_sfx_combat_master_volume()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_combat_master_volume());
    }

    // optional int32 sfx_combat_impacts_volume = 18;
    if (has_sfx_combat_impacts_volume()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_combat_impacts_volume());
    }

    // optional int32 sfx_combat_weapon_volume = 19;
    if (has_sfx_combat_weapon_volume()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_combat_weapon_volume());
    }

    // optional int32 sfx_combat_gore_volume = 20;
    if (has_sfx_combat_gore_volume()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->sfx_combat_gore_volume());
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
