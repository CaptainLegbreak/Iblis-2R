// Blizzard::Telemetry::Fenway::Client::CharacterCreated::~CharacterCreated, as protoc wrote it in frontend_character_created.pb.cc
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::CharacterCreated::CharacterCreated() {}

// 0x0000000140D6C870 thunk vdtor:Blizzard::Telemetry::Fenway::Client::CharacterCreated
