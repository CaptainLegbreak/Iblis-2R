// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::SerializeWithCachedSizes, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D79150
void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate.QuestRewardDetails)
  // optional uint32 quest_id = 1;
  if (has_quest_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->quest_id(), output);
  }

  // optional string quest_name = 2;
  if (has_quest_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->quest_name(), output);
  }

  // optional string quest_reward = 3;
  if (has_quest_reward()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->quest_reward(), output);
  }

  // optional uint64 duration_owned_ms = 4;
  if (has_duration_owned_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->duration_owned_ms(), output);
  }

  // optional bool used = 5;
  if (has_used()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->used(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate.QuestRewardDetails)
}
