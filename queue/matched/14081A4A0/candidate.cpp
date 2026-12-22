// Blizzard::Telemetry::MessageOptions::ByteSize, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014081A4A0
int Blizzard::Telemetry::MessageOptions::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool realtime = 100;
    if (has_realtime()) {
      total_size += 2 + 1;
    }

    // optional bool longterm = 150;
    if (has_longterm()) {
      total_size += 2 + 1;
    }

    // optional bool metric_set = 200;
    if (has_metric_set()) {
      total_size += 2 + 1;
    }

    // optional bool metric = 201;
    if (has_metric()) {
      total_size += 2 + 1;
    }

    // optional bool entity_time_series = 301;
    if (has_entity_time_series()) {
      total_size += 2 + 1;
    }

    // optional bool logging = 401;
    if (has_logging()) {
      total_size += 2 + 1;
    }

    // optional string attribution = 501;
    if (has_attribution()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->attribution());
    }

    // optional string crm = 601;
    if (has_crm()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->crm());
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
