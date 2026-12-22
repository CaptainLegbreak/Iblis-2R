// Blizzard::Telemetry::Fenway::Client::CharacterDeleted::New, as protoc wrote it in frontend_character_deleted.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "frontend_character_deleted.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CharacterDeleted* CharacterDeleted_default_instance_;   // 0x0000000141DDCE20
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::CharacterDeleted::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  total_offline_characters_ = 0u;
  total_online_characters_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::CharacterDeleted::CharacterDeleted()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.CharacterDeleted)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::CharacterDeleted::SharedDtor() {
  if (this != CharacterDeleted_default_instance_) {
    delete user_data_;
    delete character_details_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CharacterDeleted::~CharacterDeleted() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CharacterDeleted)
  SharedDtor();
}

// 0x0000000140741A60
Blizzard::Telemetry::Fenway::Client::CharacterDeleted* Blizzard::Telemetry::Fenway::Client::CharacterDeleted::New() const {
  return new CharacterDeleted;
}
