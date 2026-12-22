// Blizzard::Telemetry::Fenway::Client::CpuDetails::ByteSize, as protoc wrote it in settings_system_cpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_cpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407504D0
int Blizzard::Telemetry::Fenway::Client::CpuDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string vendor = 1;
    if (has_vendor()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->vendor());
    }

    // optional string brand = 2;
    if (has_brand()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->brand());
    }

    // optional uint64 frequency = 3;
    if (has_frequency()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->frequency());
    }

    // optional uint32 core_count = 4;
    if (has_core_count()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->core_count());
    }

    // optional uint32 hardware_thread_count = 5;
    if (has_hardware_thread_count()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->hardware_thread_count());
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
