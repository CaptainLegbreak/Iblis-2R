// Blizzard::Telemetry::Fenway::Client::AttackerState::Clear, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// common_attacker_state.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::UniqueBonusState::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<UniqueBonusState*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(aura_enchanted_, mana_burn_);
  }
  if (_has_bits_[8 / 32] & 7936) {
    ZR_(multi_shot_, teleport_);
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x000000014075F000
void Blizzard::Telemetry::Fenway::Client::AttackerState::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<AttackerState*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 251) {
    ZR_(attacker_id_, attacker_type_);
    if (has_attacker_name()) {
      if (attacker_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        attacker_name_->clear();
      }
    }
    if (has_skill_state()) {
      if (skill_state_ != NULL) skill_state_->::Blizzard::Telemetry::Fenway::Client::SkillState::Clear();
    }
    if (has_inventory_state()) {
      if (inventory_state_ != NULL) inventory_state_->::Blizzard::Telemetry::Fenway::Client::InventoryState::Clear();
    }
    champion_bonus_ = 0;
    if (has_unique_bonuses()) {
      if (unique_bonuses_ != NULL) unique_bonuses_->::Blizzard::Telemetry::Fenway::Client::UniqueBonusState::Clear();
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  stats_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
