// Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::ByteSize, as protoc wrote it in network_d2rservices_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_d2rservices_disconnect.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071F870
int Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
    if (has_user_data()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->user_data());
    }

    // optional uint64 connection_duration_ms = 2;
    if (has_connection_duration_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->connection_duration_ms());
    }

    // optional uint64 error = 3;
    if (has_error()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->error());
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
