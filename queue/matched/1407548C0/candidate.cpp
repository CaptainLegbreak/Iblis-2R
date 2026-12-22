// Blizzard::Telemetry::Fenway::Client::MemoryDetails::SerializeWithCachedSizes, as protoc wrote it in settings_system_memory.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407548C0
void Blizzard::Telemetry::Fenway::Client::MemoryDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.MemoryDetails)
  // optional float total_memory_gb = 1;
  if (has_total_memory_gb()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(1, this->total_memory_gb(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.MemoryDetails)
}
