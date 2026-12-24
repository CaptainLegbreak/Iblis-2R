// Blizzard::Telemetry::Fenway::Client::QuestUpdate::mutable_quest_progress_details, as protoc wrote it in game_quest_update.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_QuestUpdate_quest_progress_details
#include "game_quest_update.pb.h"
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::SharedCtor() {
  _cached_size_ = 0;
  quest_id_ = 0u;
  quest_title_id_ = 0u;
  quest_step_ = 0u;
  quest_step_description_id_ = 0u;
  quest_duration_ms_ = GOOGLE_ULONGLONG(0);
  complete_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::QuestUpdate_QuestProgressDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::~QuestUpdate_QuestProgressDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
  SharedDtor();
}

// 0x00000001400787B0
::Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails* Blizzard::Telemetry::Fenway::Client::QuestUpdate::mutable_quest_progress_details() {
  set_has_quest_progress_details();
  if (quest_progress_details_ == NULL) quest_progress_details_ = new ::Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.QuestUpdate.quest_progress_details)
  return quest_progress_details_;
}
