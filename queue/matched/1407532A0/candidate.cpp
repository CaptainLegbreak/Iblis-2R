// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::~OnlineGameCreationSettings, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static OnlineGameCreationSettings* OnlineGameCreationSettings_default_instance_;   // 0x0000000141DDCE88
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::SharedDtor() {
  if (difficulty_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete difficulty_;
  }
  if (this != OnlineGameCreationSettings_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::~OnlineGameCreationSettings() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::OnlineGameCreationSettings() {}

// 0x00000001407532A0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings
