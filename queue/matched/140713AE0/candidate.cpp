// Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_online_game_creation_settings, as protoc wrote it in client_game_closed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_GameClientClosed_online_game_creation_settings
#include "client_game_closed.pb.h"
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

// 0x0000000140713AE0
::Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings* Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_online_game_creation_settings() {
  set_has_online_game_creation_settings();
  if (online_game_creation_settings_ == NULL) online_game_creation_settings_ = new ::Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientClosed.online_game_creation_settings)
  return online_game_creation_settings_;
}
