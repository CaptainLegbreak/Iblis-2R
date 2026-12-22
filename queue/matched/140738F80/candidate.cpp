// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::New, as protoc wrote it in client_keybindings_updated.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::KeybindingsUpdated()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::SharedDtor() {
  if (this != KeybindingsUpdated_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::~KeybindingsUpdated() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated)
  SharedDtor();
}

// 0x0000000140738F80
Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated* Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::New() const {
  return new KeybindingsUpdated;
}
