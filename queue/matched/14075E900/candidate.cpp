// Blizzard::Telemetry::Fenway::Client::UniqueBonusState::ByteSize, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075E900
int Blizzard::Telemetry::Fenway::Client::UniqueBonusState::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool aura_enchanted = 1;
    if (has_aura_enchanted()) {
      total_size += 1 + 1;
    }

    // optional bool cursed = 2;
    if (has_cursed()) {
      total_size += 1 + 1;
    }

    // optional bool cold_enchanted = 3;
    if (has_cold_enchanted()) {
      total_size += 1 + 1;
    }

    // optional bool extra_fast = 4;
    if (has_extra_fast()) {
      total_size += 1 + 1;
    }

    // optional bool fire_enchanted = 5;
    if (has_fire_enchanted()) {
      total_size += 1 + 1;
    }

    // optional bool lightning_enchanted = 6;
    if (has_lightning_enchanted()) {
      total_size += 1 + 1;
    }

    // optional bool magic_resistant = 7;
    if (has_magic_resistant()) {
      total_size += 1 + 1;
    }

    // optional bool mana_burn = 8;
    if (has_mana_burn()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional bool multi_shot = 9;
    if (has_multi_shot()) {
      total_size += 1 + 1;
    }

    // optional bool spectral_hit = 10;
    if (has_spectral_hit()) {
      total_size += 1 + 1;
    }

    // optional bool stone_skin = 11;
    if (has_stone_skin()) {
      total_size += 1 + 1;
    }

    // optional bool extra_strong = 12;
    if (has_extra_strong()) {
      total_size += 1 + 1;
    }

    // optional bool teleport = 13;
    if (has_teleport()) {
      total_size += 1 + 1;
    }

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
