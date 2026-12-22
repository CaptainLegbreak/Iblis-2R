// Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::New, as protoc wrote it in frontend_lobby_activity_changed.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  duration_spent_ms_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::LobbyActivityChanged()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::SharedDtor() {
  if (this != LobbyActivityChanged_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::~LobbyActivityChanged() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
  SharedDtor();
}

// 0x0000000140D73CC0
Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged* Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::New() const {
  return new LobbyActivityChanged;
}
