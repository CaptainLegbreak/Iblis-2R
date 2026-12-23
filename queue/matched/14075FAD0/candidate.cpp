// Blizzard::Telemetry::Fenway::Client::AttackerState::SerializeWithCachedSizesToArray, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_attacker_state.ltcg.h"

// 0x000000014075FAD0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::AttackerState::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.AttackerState)
  // optional uint32 attacker_id = 1;
  if (has_attacker_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->attacker_id(), target);
  }

  // optional string attacker_name = 2;
  if (has_attacker_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->attacker_name(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 3;
  for (int i = 0; i < this->stats_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->stats(i), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 4;
  if (has_skill_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->skill_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 5;
  if (has_inventory_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->inventory_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.AttackerType attacker_type = 6;
  if (has_attacker_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      6, this->attacker_type(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.ChampionBonus champion_bonus = 7;
  if (has_champion_bonus()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      7, this->champion_bonus(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UniqueBonusState unique_bonuses = 8;
  if (has_unique_bonuses()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        8, this->unique_bonuses(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.AttackerState)
  return target;
}
