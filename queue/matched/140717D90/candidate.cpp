// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::GpuDetails>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#include "settings_system_gpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GpuDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GpuDetails)
  // optional uint32 vendor_id = 1;
  if (has_vendor_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->vendor_id(), target);
  }

  // optional uint32 device_id = 2;
  if (has_device_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->device_id(), target);
  }

  // optional string device_name = 3;
  if (has_device_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->device_name(), target);
  }

  // optional uint64 driver_version = 4;
  if (has_driver_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->driver_version(), target);
  }

  // optional float video_memory_size_gb = 6;
  if (has_video_memory_size_gb()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(6, this->video_memory_size_gb(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GpuDetails)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000140717D90
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::GpuDetails& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::GpuDetails::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::GpuDetails
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
