// Blizzard::Telemetry::Fenway::Client::SkillPointUsed::New, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::SkillPointUsed::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  skill_update_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::SkillPointUsed::SkillPointUsed()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.SkillPointUsed)
}

// 0x0000000140D72230
Blizzard::Telemetry::Fenway::Client::SkillPointUsed* Blizzard::Telemetry::Fenway::Client::SkillPointUsed::New() const {
  return new SkillPointUsed;
}
