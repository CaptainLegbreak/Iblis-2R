// Blizzard::Telemetry::Fenway::Client::MemoryDetails::SerializeWithCachedSizesToArray, as protoc wrote it in settings_system_memory.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140754910
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::MemoryDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.MemoryDetails)
  // optional float total_memory_gb = 1;
  if (has_total_memory_gb()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(1, this->total_memory_gb(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.MemoryDetails)
  return target;
}
