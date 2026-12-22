// Blizzard::Telemetry::Fenway::Client::GpuDetails::SerializeWithCachedSizes, as protoc wrote it in settings_system_gpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_gpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140756810
void Blizzard::Telemetry::Fenway::Client::GpuDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.GpuDetails)
  // optional uint32 vendor_id = 1;
  if (has_vendor_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->vendor_id(), output);
  }

  // optional uint32 device_id = 2;
  if (has_device_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->device_id(), output);
  }

  // optional string device_name = 3;
  if (has_device_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->device_name(), output);
  }

  // optional uint64 driver_version = 4;
  if (has_driver_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->driver_version(), output);
  }

  // optional float video_memory_size_gb = 6;
  if (has_video_memory_size_gb()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(6, this->video_memory_size_gb(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.GpuDetails)
}
