// Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::ByteSize, as protoc wrote it in game_quest_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140722DE0
int Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 quest_id = 1;
    if (has_quest_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->quest_id());
    }

    // optional uint32 quest_title_id = 2;
    if (has_quest_title_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->quest_title_id());
    }

    // optional uint32 quest_step = 3;
    if (has_quest_step()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->quest_step());
    }

    // optional uint32 quest_step_description_id = 4;
    if (has_quest_step_description_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->quest_step_description_id());
    }

    // optional uint64 quest_duration_ms = 5;
    if (has_quest_duration_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->quest_duration_ms());
    }

    // optional bool complete = 6;
    if (has_complete()) {
      total_size += 1 + 1;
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
