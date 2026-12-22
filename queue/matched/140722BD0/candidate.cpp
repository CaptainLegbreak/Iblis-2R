// Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::SerializeWithCachedSizes, as protoc wrote it in game_quest_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140722BD0
void Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
  // optional uint32 quest_id = 1;
  if (has_quest_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->quest_id(), output);
  }

  // optional uint32 quest_title_id = 2;
  if (has_quest_title_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->quest_title_id(), output);
  }

  // optional uint32 quest_step = 3;
  if (has_quest_step()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->quest_step(), output);
  }

  // optional uint32 quest_step_description_id = 4;
  if (has_quest_step_description_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->quest_step_description_id(), output);
  }

  // optional uint64 quest_duration_ms = 5;
  if (has_quest_duration_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->quest_duration_ms(), output);
  }

  // optional bool complete = 6;
  if (has_complete()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->complete(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
}
