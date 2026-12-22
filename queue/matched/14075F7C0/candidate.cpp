// Blizzard::Telemetry::Fenway::Client::AttackerState::SerializeWithCachedSizes, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075F7C0
void Blizzard::Telemetry::Fenway::Client::AttackerState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.AttackerState)
  // optional uint32 attacker_id = 1;
  if (has_attacker_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->attacker_id(), output);
  }

  // optional string attacker_name = 2;
  if (has_attacker_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->attacker_name(), output);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 3;
  for (int i = 0; i < this->stats_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->stats(i), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 4;
  if (has_skill_state()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->skill_state(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 5;
  if (has_inventory_state()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->inventory_state(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.AttackerType attacker_type = 6;
  if (has_attacker_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      6, this->attacker_type(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.ChampionBonus champion_bonus = 7;
  if (has_champion_bonus()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      7, this->champion_bonus(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UniqueBonusState unique_bonuses = 8;
  if (has_unique_bonuses()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->unique_bonuses(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.AttackerState)
}
