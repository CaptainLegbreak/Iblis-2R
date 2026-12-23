// Blizzard::Telemetry::Fenway::Client::CpuDetails::SerializeWithCachedSizesToArray, as protoc wrote it in settings_system_cpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#include "settings_system_cpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140750410
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::CpuDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.CpuDetails)
  // optional string vendor = 1;
  if (has_vendor()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->vendor(), target);
  }

  // optional string brand = 2;
  if (has_brand()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->brand(), target);
  }

  // optional uint64 frequency = 3;
  if (has_frequency()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->frequency(), target);
  }

  // optional uint32 core_count = 4;
  if (has_core_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->core_count(), target);
  }

  // optional uint32 hardware_thread_count = 5;
  if (has_hardware_thread_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(5, this->hardware_thread_count(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.CpuDetails)
  return target;
}
