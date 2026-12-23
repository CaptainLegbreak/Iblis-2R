// Blizzard::Telemetry::Fenway::Client::UniqueBonusState::SerializeWithCachedSizesToArray, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_attacker_state.ltcg.h"

// 0x000000014075E740
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::UniqueBonusState::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  // optional bool aura_enchanted = 1;
  if (has_aura_enchanted()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(1, this->aura_enchanted(), target);
  }

  // optional bool cursed = 2;
  if (has_cursed()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->cursed(), target);
  }

  // optional bool cold_enchanted = 3;
  if (has_cold_enchanted()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->cold_enchanted(), target);
  }

  // optional bool extra_fast = 4;
  if (has_extra_fast()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->extra_fast(), target);
  }

  // optional bool fire_enchanted = 5;
  if (has_fire_enchanted()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->fire_enchanted(), target);
  }

  // optional bool lightning_enchanted = 6;
  if (has_lightning_enchanted()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->lightning_enchanted(), target);
  }

  // optional bool magic_resistant = 7;
  if (has_magic_resistant()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->magic_resistant(), target);
  }

  // optional bool mana_burn = 8;
  if (has_mana_burn()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->mana_burn(), target);
  }

  // optional bool multi_shot = 9;
  if (has_multi_shot()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->multi_shot(), target);
  }

  // optional bool spectral_hit = 10;
  if (has_spectral_hit()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(10, this->spectral_hit(), target);
  }

  // optional bool stone_skin = 11;
  if (has_stone_skin()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->stone_skin(), target);
  }

  // optional bool extra_strong = 12;
  if (has_extra_strong()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(12, this->extra_strong(), target);
  }

  // optional bool teleport = 13;
  if (has_teleport()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(13, this->teleport(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  return target;
}
