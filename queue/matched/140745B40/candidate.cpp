// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::ByteSize, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140745B40
int Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string new_input_method = 1;
    if (has_new_input_method()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->new_input_method());
    }

    // optional string previous_input_method = 2;
    if (has_previous_input_method()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->previous_input_method());
    }

    // optional uint64 previous_input_use_duration_ms = 3;
    if (has_previous_input_use_duration_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->previous_input_use_duration_ms());
    }

  }
  // repeated string open_ui_panels = 4;
  total_size += 1 * this->open_ui_panels_size();
  for (int i = 0; i < this->open_ui_panels_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->open_ui_panels(i));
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
