// Blizzard::Telemetry::Fenway::Client::CharacterCreated::SerializeWithCachedSizesToArray, as protoc wrote it in frontend_character_created.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "frontend_character_created.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "frontend_character_created.ltcg.h"

// 0x0000000140D6CBD0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::CharacterCreated::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.CharacterCreated)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 2;
  if (has_character_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->character_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->game_context(), target);
  }

  // optional uint32 total_offline_characters = 4;
  if (has_total_offline_characters()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->total_offline_characters(), target);
  }

  // optional uint32 total_online_characters = 5;
  if (has_total_online_characters()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(5, this->total_online_characters(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.CharacterCreated)
  return target;
}
