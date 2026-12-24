// Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::New, as protoc wrote it in game_quest_reward_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "game_quest_reward_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static QuestRewardUpdate_QuestRewardDetails* QuestRewardUpdate_QuestRewardDetails_default_instance_;   // 0x0000000141DEB8E8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  quest_id_ = 0u;
  quest_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  quest_reward_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  duration_owned_ms_ = GOOGLE_ULONGLONG(0);
  used_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::QuestRewardUpdate_QuestRewardDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate.QuestRewardDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::SharedDtor() {
  if (quest_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete quest_name_;
  }
  if (quest_reward_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete quest_reward_;
  }
  if (this != QuestRewardUpdate_QuestRewardDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::~QuestRewardUpdate_QuestRewardDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.QuestRewardUpdate.QuestRewardDetails)
  SharedDtor();
}

// 0x0000000140D78CB0
Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails* Blizzard::Telemetry::Fenway::Client::QuestRewardUpdate_QuestRewardDetails::New() const {
  return new QuestRewardUpdate_QuestRewardDetails;
}
