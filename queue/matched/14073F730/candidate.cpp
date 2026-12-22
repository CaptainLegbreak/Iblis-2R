// Blizzard::Telemetry::Fenway::Client::GameContext::~GameContext, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_SHDTOR __forceinline
#define IBLIS_LOCAL
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameContext* GameContext_default_instance_;   // 0x0000000141DDCE18
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GameContext::SharedDtor() {
  if (game_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete game_type_;
  }
  if (game_difficulty_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete game_difficulty_;
  }
  if (preset_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete preset_name_;
  }
  if (biome_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete biome_name_;
  }
  if (this != GameContext_default_instance_) {
    delete current_level_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GameContext::~GameContext() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GameContext)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::GameContext::GameContext() {}

// 0x000000014073F730 thunk vdtor:Blizzard::Telemetry::Fenway::Client::GameContext
