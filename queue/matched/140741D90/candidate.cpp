// Blizzard::Telemetry::Fenway::Client::CharacterDeleted::SerializeWithCachedSizes, as protoc wrote it in frontend_character_deleted.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_character_deleted.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140741D90
void Blizzard::Telemetry::Fenway::Client::CharacterDeleted::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.CharacterDeleted)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 2;
  if (has_character_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->character_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
  if (has_game_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->game_context(), output);
  }

  // optional uint32 total_offline_characters = 4;
  if (has_total_offline_characters()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->total_offline_characters(), output);
  }

  // optional uint32 total_online_characters = 5;
  if (has_total_online_characters()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->total_online_characters(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.CharacterDeleted)
}
