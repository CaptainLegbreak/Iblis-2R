// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::ByteSize, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140714C40
int Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 closed_at = 1;
    if (has_closed_at()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->closed_at());
    }

    // optional uint64 duration_open_ms = 2;
    if (has_duration_open_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->duration_open_ms());
    }

    // optional string location_closed_from = 3;
    if (has_location_closed_from()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->location_closed_from());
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
