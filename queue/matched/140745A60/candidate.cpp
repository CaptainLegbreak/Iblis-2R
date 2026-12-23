// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::SerializeWithCachedSizesToArray, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140745A60
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod.InputMethodUsage)
  // optional string new_input_method = 1;
  if (has_new_input_method()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->new_input_method(), target);
  }

  // optional string previous_input_method = 2;
  if (has_previous_input_method()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->previous_input_method(), target);
  }

  // optional uint64 previous_input_use_duration_ms = 3;
  if (has_previous_input_use_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->previous_input_use_duration_ms(), target);
  }

  // repeated string open_ui_panels = 4;
  for (int i = 0; i < this->open_ui_panels_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteStringToArray(4, this->open_ui_panels(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod.InputMethodUsage)
  return target;
}
