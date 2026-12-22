// Blizzard::Telemetry::Fenway::Client::UniqueBonusState::SerializeWithCachedSizes, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075E4B0
void Blizzard::Telemetry::Fenway::Client::UniqueBonusState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
  // optional bool aura_enchanted = 1;
  if (has_aura_enchanted()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->aura_enchanted(), output);
  }

  // optional bool cursed = 2;
  if (has_cursed()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->cursed(), output);
  }

  // optional bool cold_enchanted = 3;
  if (has_cold_enchanted()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->cold_enchanted(), output);
  }

  // optional bool extra_fast = 4;
  if (has_extra_fast()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->extra_fast(), output);
  }

  // optional bool fire_enchanted = 5;
  if (has_fire_enchanted()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->fire_enchanted(), output);
  }

  // optional bool lightning_enchanted = 6;
  if (has_lightning_enchanted()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->lightning_enchanted(), output);
  }

  // optional bool magic_resistant = 7;
  if (has_magic_resistant()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->magic_resistant(), output);
  }

  // optional bool mana_burn = 8;
  if (has_mana_burn()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->mana_burn(), output);
  }

  // optional bool multi_shot = 9;
  if (has_multi_shot()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->multi_shot(), output);
  }

  // optional bool spectral_hit = 10;
  if (has_spectral_hit()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->spectral_hit(), output);
  }

  // optional bool stone_skin = 11;
  if (has_stone_skin()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(11, this->stone_skin(), output);
  }

  // optional bool extra_strong = 12;
  if (has_extra_strong()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(12, this->extra_strong(), output);
  }

  // optional bool teleport = 13;
  if (has_teleport()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(13, this->teleport(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.UniqueBonusState)
}
