// Blizzard::Telemetry::Fenway::Client::CharacterConverted::New, as protoc wrote it in frontend_character_converted.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "frontend_character_converted.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CharacterConverted* CharacterConverted_default_instance_;   // 0x0000000141DDCE28
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::CharacterConverted::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::CharacterConverted::CharacterConverted()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.CharacterConverted)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::CharacterConverted::SharedDtor() {
  if (this != CharacterConverted_default_instance_) {
    delete user_data_;
    delete character_details_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CharacterConverted::~CharacterConverted() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CharacterConverted)
  SharedDtor();
}

// 0x0000000140742D90
Blizzard::Telemetry::Fenway::Client::CharacterConverted* Blizzard::Telemetry::Fenway::Client::CharacterConverted::New() const {
  return new CharacterConverted;
}
