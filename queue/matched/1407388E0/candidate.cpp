// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::SerializeWithCachedSizesToArray, as protoc wrote it in client_keybindings_updated.pb.cc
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
#include "client_keybindings_updated.ltcg.h"

// 0x00000001407388E0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::SerializeWithCachedSizesToArray(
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
