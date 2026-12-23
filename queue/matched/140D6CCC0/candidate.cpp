// Blizzard::Telemetry::Fenway::Client::CharacterCreated::ByteSize, as protoc wrote it in frontend_character_created.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "frontend_character_created.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "frontend_character_created.ltcg.h"

// 0x0000000140D6CCC0
int Blizzard::Telemetry::Fenway::Client::CharacterCreated::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const CharacterCreated* default_instance = default_instance_;
    // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
    if (has_user_data()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (user_data_ != NULL ? *user_data_ : *default_instance->user_data_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 2;
    if (has_character_details()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (character_details_ != NULL ? *character_details_ : *default_instance->character_details_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
    if (has_game_context()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (game_context_ != NULL ? *game_context_ : *default_instance->game_context_));
    }

    // optional uint32 total_offline_characters = 4;
    if (has_total_offline_characters()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->total_offline_characters());
    }

    // optional uint32 total_online_characters = 5;
    if (has_total_online_characters()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->total_online_characters());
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
