// Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::~LobbyActivityChanged, as protoc wrote it in frontend_lobby_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "frontend_lobby_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LobbyActivityChanged* LobbyActivityChanged_default_instance_;   // 0x0000000141DEB8D0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::SharedDtor() {
  if (this != LobbyActivityChanged_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::~LobbyActivityChanged() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::LobbyActivityChanged() {}

// 0x0000000140D73C30 thunk vdtor:Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged
