// Blizzard::Telemetry::Fenway::Client::QuestUpdate::New, as protoc wrote it in game_quest_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::QuestUpdate::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  quest_progress_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::QuestUpdate::QuestUpdate()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.QuestUpdate)
}

// 0x00000001407233A0
Blizzard::Telemetry::Fenway::Client::QuestUpdate* Blizzard::Telemetry::Fenway::Client::QuestUpdate::New() const {
  return new QuestUpdate;
}
