// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::SerializeWithCachedSizes, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140745980
void Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod.InputMethodUsage)
  // optional string new_input_method = 1;
  if (has_new_input_method()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->new_input_method(), output);
  }

  // optional string previous_input_method = 2;
  if (has_previous_input_method()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->previous_input_method(), output);
  }

  // optional uint64 previous_input_use_duration_ms = 3;
  if (has_previous_input_use_duration_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(3, this->previous_input_use_duration_ms(), output);
  }

  // repeated string open_ui_panels = 4;
  for (int i = 0; i < this->open_ui_panels_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      4, this->open_ui_panels(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod.InputMethodUsage)
}
