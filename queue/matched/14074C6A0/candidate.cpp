// Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::~GlobalGameCreationSettings, as protoc wrote it in settings_game_global_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "settings_game_global_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GlobalGameCreationSettings* GlobalGameCreationSettings_default_instance_;   // 0x0000000141DDCE60
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::SharedDtor() {
  if (item_drop_spacing_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete item_drop_spacing_;
  }
  if (this != GlobalGameCreationSettings_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::~GlobalGameCreationSettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GlobalGameCreationSettings)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::GlobalGameCreationSettings() {}

// 0x000000014074C6A0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings
