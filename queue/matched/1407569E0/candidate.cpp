// Blizzard::Telemetry::Fenway::Client::GpuDetails::ByteSize, as protoc wrote it in settings_system_gpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_gpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407569E0
int Blizzard::Telemetry::Fenway::Client::GpuDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 vendor_id = 1;
    if (has_vendor_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->vendor_id());
    }

    // optional uint32 device_id = 2;
    if (has_device_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->device_id());
    }

    // optional string device_name = 3;
    if (has_device_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->device_name());
    }

    // optional uint64 driver_version = 4;
    if (has_driver_version()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->driver_version());
    }

    // optional float video_memory_size_gb = 6;
    if (has_video_memory_size_gb()) {
      total_size += 1 + 4;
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
