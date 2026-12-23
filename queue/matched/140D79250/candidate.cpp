// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::SerializeWithCachedSizesToArray, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Bool
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D79250
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate.QuestRewardDetails)
  // optional uint32 quest_id = 1;
  if (has_quest_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->quest_id(), target);
  }

  // optional string quest_name = 2;
  if (has_quest_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->quest_name(), target);
  }

  // optional string quest_reward = 3;
  if (has_quest_reward()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->quest_reward(), target);
  }

  // optional uint64 duration_owned_ms = 4;
  if (has_duration_owned_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->duration_owned_ms(), target);
  }

  // optional bool used = 5;
  if (has_used()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(5, this->used(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate.QuestRewardDetails)
  return target;
}
