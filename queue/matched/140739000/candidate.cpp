// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::Clear, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140739000
void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::Clear() {
  if (has_user_data()) {
    if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
  }
  keybinding_commands_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
