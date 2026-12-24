// Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_global_game_creation_settings, as protoc wrote it in client_game_closed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_GameClientClosed_global_game_creation_settings
#include "client_game_closed.pb.h"
#include "settings_game_global_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GlobalGameCreationSettings* GlobalGameCreationSettings_default_instance_;   // 0x0000000141CEDC50
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  item_drop_spacing_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::GlobalGameCreationSettings()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GlobalGameCreationSettings)
}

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

// 0x00000001406A3C70
::Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings* Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_global_game_creation_settings() {
  set_has_global_game_creation_settings();
  if (global_game_creation_settings_ == NULL) global_game_creation_settings_ = new ::Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientClosed.global_game_creation_settings)
  return global_game_creation_settings_;
}
