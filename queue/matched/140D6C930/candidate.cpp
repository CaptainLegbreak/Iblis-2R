// Blizzard::Telemetry::Fenway::Client::CharacterCreated::New, as protoc wrote it in frontend_character_created.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "frontend_character_created.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CharacterCreated* CharacterCreated_default_instance_;   // 0x0000000141DEB898
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::CharacterCreated::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  total_offline_characters_ = 0u;
  total_online_characters_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::CharacterCreated::CharacterCreated()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.CharacterCreated)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::CharacterCreated::SharedDtor() {
  if (this != CharacterCreated_default_instance_) {
    delete user_data_;
    delete character_details_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CharacterCreated::~CharacterCreated() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CharacterCreated)
  SharedDtor();
}

// 0x0000000140D6C930
Blizzard::Telemetry::Fenway::Client::CharacterCreated* Blizzard::Telemetry::Fenway::Client::CharacterCreated::New() const {
  return new CharacterCreated;
}
