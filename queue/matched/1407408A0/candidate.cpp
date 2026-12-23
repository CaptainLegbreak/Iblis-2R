// Blizzard::Telemetry::Fenway::Client::GameContext::ByteSize, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_game_context.ltcg.h"

// common_game_context.pb.cc, inlined here by link-time code generation
__forceinline int Blizzard::Telemetry::Fenway::Client::Level::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->id());
    }

    // optional string name = 2;
    if (has_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->name());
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

// 0x00000001407408A0
int Blizzard::Telemetry::Fenway::Client::GameContext::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string game_type = 1;
    if (has_game_type()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->game_type());
    }

    // optional string game_difficulty = 2;
    if (has_game_difficulty()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->game_difficulty());
    }

    // optional bool is_expansion = 3 [deprecated = true];
    if (has_is_expansion()) {
      total_size += 1 + 1;
    }

    // optional bool is_ladder = 4;
    if (has_is_ladder()) {
      total_size += 1 + 1;
    }

    // optional bool completed_game = 5;
    if (has_completed_game()) {
      total_size += 1 + 1;
    }

    // optional uint32 completing_act = 6;
    if (has_completing_act()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->completing_act());
    }

    // optional string preset_name = 7;
    if (has_preset_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->preset_name());
    }

    // optional bool in_frontend = 8;
    if (has_in_frontend()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional .Blizzard.Telemetry.Fenway.Client.Level current_level = 9;
    if (has_current_level()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->current_level());
    }

    // optional uint32 player_x = 10;
    if (has_player_x()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->player_x());
    }

    // optional uint32 player_y = 11;
    if (has_player_y()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->player_y());
    }

    // optional uint32 game_seed = 12;
    if (has_game_seed()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->game_seed());
    }

    // optional string biome_name = 13;
    if (has_biome_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->biome_name());
    }

    // optional uint32 game_version = 14;
    if (has_game_version()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->game_version());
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
