// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::~KeybindingsUpdated, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static KeybindingsUpdated* KeybindingsUpdated_default_instance_;   // 0x0000000141DDCDE0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::SharedDtor() {
  if (this != KeybindingsUpdated_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::~KeybindingsUpdated() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::KeybindingsUpdated() {}

// 0x0000000140738EE0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated
