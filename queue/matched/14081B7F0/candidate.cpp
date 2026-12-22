// Blizzard::Telemetry::FieldOptions::ByteSize, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014081B7F0
int Blizzard::Telemetry::FieldOptions::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string mapped_type = 1;
    if (has_mapped_type()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->mapped_type());
    }

    // optional string elastic_analyzer = 100;
    if (has_elastic_analyzer()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->elastic_analyzer());
    }

    // optional bool realtime = 200;
    if (has_realtime()) {
      total_size += 2 + 1;
    }

    // optional string elastic_path_move = 300;
    if (has_elastic_path_move()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->elastic_path_move());
    }

    // optional string crm_field_name = 400;
    if (has_crm_field_name()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->crm_field_name());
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
