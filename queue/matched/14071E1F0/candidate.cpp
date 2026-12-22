// Blizzard::Telemetry::Fenway::Client::SettingsUpdated::~SettingsUpdated, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SettingsUpdated* SettingsUpdated_default_instance_;   // 0x0000000141DDCD40
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::SettingsUpdated::SharedDtor() {
  if (this != SettingsUpdated_default_instance_) {
    delete user_data_;
    delete setting_option_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::SettingsUpdated::~SettingsUpdated() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.SettingsUpdated)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::SettingsUpdated::SettingsUpdated() {}

// 0x000000014071E1F0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::SettingsUpdated
