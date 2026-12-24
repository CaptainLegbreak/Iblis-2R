// Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::New, as protoc wrote it in settings_game_global_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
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

// 0x000000014074C790
Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings* Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::New() const {
  return new GlobalGameCreationSettings;
}
