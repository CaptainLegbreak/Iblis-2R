// Blizzard::Telemetry::Fenway::Client::GameContext::~GameContext, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_SHDTOR __forceinline
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"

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
  if (this != default_instance_) {
    delete current_level_;
  }
}

// 0x000000014073F790
IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GameContext::~GameContext() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GameContext)
  SharedDtor();
}
