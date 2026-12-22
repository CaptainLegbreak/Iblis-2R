// Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::ByteSize, as protoc wrote it in network_bgs_util_query_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_bgs_util_query_attempt.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140720AA0
int Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
    if (has_user_data()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->user_data());
    }

    // optional uint64 attempt_duration_ms = 2;
    if (has_attempt_duration_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->attempt_duration_ms());
    }

    // optional uint64 time_since_last_attempt_ms = 3;
    if (has_time_since_last_attempt_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->time_since_last_attempt_ms());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.BGSUtilError error = 4;
    if (has_error()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->error());
    }

    // optional uint64 bgs_error = 5;
    if (has_bgs_error()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->bgs_error());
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
