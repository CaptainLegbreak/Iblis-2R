// Blizzard::Telemetry::Fenway::Client::AttackerState::ByteSize, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::SkillState>(const ::Blizzard::Telemetry::Fenway::Client::SkillState& value);   // 0x00000001407254D0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::InventoryState>(const ::Blizzard::Telemetry::Fenway::Client::InventoryState& value);   // 0x0000000140725350
template <>
int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(const ::Blizzard::Telemetry::Fenway::Client::StatEntry& value);   // 0x00000001407255D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014075FCA0
int Blizzard::Telemetry::Fenway::Client::AttackerState::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 attacker_id = 1;
    if (has_attacker_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->attacker_id());
    }

    // optional string attacker_name = 2;
    if (has_attacker_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->attacker_name());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 4;
    if (has_skill_state()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->skill_state());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 5;
    if (has_inventory_state()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->inventory_state());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.AttackerType attacker_type = 6;
    if (has_attacker_type()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->attacker_type());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.AttackerState.ChampionBonus champion_bonus = 7;
    if (has_champion_bonus()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->champion_bonus());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.UniqueBonusState unique_bonuses = 8;
    if (has_unique_bonuses()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->unique_bonuses());
    }

  }
  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 3;
  total_size += 1 * this->stats_size();
  for (int i = 0; i < this->stats_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->stats(i));
  }

  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
