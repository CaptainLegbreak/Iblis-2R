// Blizzard::Telemetry::Fenway::Client::CharacterConverted::~CharacterConverted, as protoc wrote it in frontend_character_converted.pb.cc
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::CharacterConverted::CharacterConverted() {}

// 0x0000000140742CD0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::CharacterConverted
