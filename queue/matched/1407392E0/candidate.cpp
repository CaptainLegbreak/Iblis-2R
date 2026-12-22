// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::SerializeWithCachedSizes, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407392E0
void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated.KeybindingCommand keybinding_commands = 2;
  for (int i = 0; i < this->keybinding_commands_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->keybinding_commands(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated)
}
