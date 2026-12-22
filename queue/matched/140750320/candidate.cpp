// Blizzard::Telemetry::Fenway::Client::CpuDetails::SerializeWithCachedSizes, as protoc wrote it in settings_system_cpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_cpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140750320
void Blizzard::Telemetry::Fenway::Client::CpuDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.CpuDetails)
  // optional string vendor = 1;
  if (has_vendor()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->vendor(), output);
  }

  // optional string brand = 2;
  if (has_brand()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->brand(), output);
  }

  // optional uint64 frequency = 3;
  if (has_frequency()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(3, this->frequency(), output);
  }

  // optional uint32 core_count = 4;
  if (has_core_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->core_count(), output);
  }

  // optional uint32 hardware_thread_count = 5;
  if (has_hardware_thread_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->hardware_thread_count(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.CpuDetails)
}
