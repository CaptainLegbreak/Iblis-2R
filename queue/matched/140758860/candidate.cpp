// Blizzard::Telemetry::Fenway::Client::StatEntry::SerializeWithCachedSizes, as protoc wrote it in common_stat_entry.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_stat_entry.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140758860
void Blizzard::Telemetry::Fenway::Client::StatEntry::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.StatEntry)
  // optional uint32 id = 1;
  if (has_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->id(), output);
  }

  // optional string name = 2;
  if (has_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->name(), output);
  }

  // optional int64 value = 3;
  if (has_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt64(3, this->value(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.StatEntry)
}
