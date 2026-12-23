// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::SerializeWithCachedSizesToArray, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// client_keybindings_updated.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated.KeybindingCommand)
  // optional string command_name = 1;
  if (has_command_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->command_name(), target);
  }

  // optional string command_type = 2;
  if (has_command_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->command_type(), target);
  }

  // optional uint32 old_value = 3;
  if (has_old_value()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->old_value(), target);
  }

  // optional uint32 new_value = 4;
  if (has_new_value()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->new_value(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated.KeybindingCommand)
  return target;
}

// 0x0000000140739450
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated.KeybindingCommand keybinding_commands = 2;
  for (int i = 0; i < this->keybinding_commands_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->keybinding_commands(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated)
  return target;
}
