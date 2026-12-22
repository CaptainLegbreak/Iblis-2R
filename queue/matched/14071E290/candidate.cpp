// Blizzard::Telemetry::Fenway::Client::SettingsUpdated::New, as protoc wrote it in client_settings_updated.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::SettingsUpdated::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  setting_option_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::SettingsUpdated::SettingsUpdated()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.SettingsUpdated)
}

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

// 0x000000014071E290
Blizzard::Telemetry::Fenway::Client::SettingsUpdated* Blizzard::Telemetry::Fenway::Client::SettingsUpdated::New() const {
  return new SettingsUpdated;
}
