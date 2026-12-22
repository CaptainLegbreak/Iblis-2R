// Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::ByteSize, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071DD10
int Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string option_name = 1;
    if (has_option_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->option_name());
    }

    // optional string old_value = 2;
    if (has_old_value()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->old_value());
    }

    // optional string new_value = 3;
    if (has_new_value()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->new_value());
    }

    // optional bool in_frontend = 4;
    if (has_in_frontend()) {
      total_size += 1 + 1;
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
