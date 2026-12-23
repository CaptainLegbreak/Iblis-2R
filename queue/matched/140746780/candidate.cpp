// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::SerializeWithCachedSizesToArray, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value, uint8* target);   // 0x00000001407252D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// client_changed_input_method.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ChangedInputMethod_InputMethodUsage::SerializeWithCachedSizesToArray(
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

// 0x0000000140746780
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.ChangedInputMethod.InputMethodUsage input_method_usage = 2;
  if (has_input_method_usage()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->input_method_usage(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->game_context(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod)
  return target;
}
