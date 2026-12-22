// Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::~BossKilled_BossDetails, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BossKilled_BossDetails* BossKilled_BossDetails_default_instance_;   // 0x0000000141DDCDB0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::SharedDtor() {
  if (boss_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete boss_name_;
  }
  if (this != BossKilled_BossDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::~BossKilled_BossDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::BossKilled_BossDetails() {}

// 0x000000014072D3F0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails
