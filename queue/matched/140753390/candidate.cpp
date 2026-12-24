// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::New, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  difficulty_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  max_number_of_players_ = 0u;
  enabled_character_level_restriction_ = false;
  max_character_level_difference_ = 0u;
  automatically_invite_players_to_party_ = false;
  automatically_accept_party_invites_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::OnlineGameCreationSettings()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
}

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

// 0x0000000140753390
Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings* Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::New() const {
  return new OnlineGameCreationSettings;
}
