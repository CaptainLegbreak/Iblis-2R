// Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::SerializeWithCachedSizesToArray, as protoc wrote it in game_quest_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_quest_update.ltcg.h"

// 0x0000000140722D00
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
  // optional uint32 quest_id = 1;
  if (has_quest_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->quest_id(), target);
  }

  // optional uint32 quest_title_id = 2;
  if (has_quest_title_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->quest_title_id(), target);
  }

  // optional uint32 quest_step = 3;
  if (has_quest_step()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->quest_step(), target);
  }

  // optional uint32 quest_step_description_id = 4;
  if (has_quest_step_description_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->quest_step_description_id(), target);
  }

  // optional uint64 quest_duration_ms = 5;
  if (has_quest_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(5, this->quest_duration_ms(), target);
  }

  // optional bool complete = 6;
  if (has_complete()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->complete(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
  return target;
}
