// Blizzard::Telemetry::Fenway::Client::ItemDetails::SerializeWithCachedSizesToArray, as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140734900
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ItemDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.ItemDetails)
  // optional int32 modifier = 1;
  if (has_modifier()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(1, this->modifier(), target);
  }

  // optional int32 primary_type = 2;
  if (has_primary_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(2, this->primary_type(), target);
  }

  // repeated int32 secondary_types = 3;
  for (int i = 0; i < this->secondary_types_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteInt32ToArray(3, this->secondary_types(i), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails.Container container = 4;
  if (has_container()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      4, this->container(), target);
  }

  // optional uint32 equipped_slot = 5;
  if (has_equipped_slot()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(5, this->equipped_slot(), target);
  }

  // optional string code = 6;
  if (has_code()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        6, this->code(), target);
  }

  // optional uint32 rare_prefix_name_id = 7;
  if (has_rare_prefix_name_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(7, this->rare_prefix_name_id(), target);
  }

  // optional uint32 rare_suffix_name_id = 8;
  if (has_rare_suffix_name_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(8, this->rare_suffix_name_id(), target);
  }

  // optional uint32 bonus_prefix_name_id = 9;
  if (has_bonus_prefix_name_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(9, this->bonus_prefix_name_id(), target);
  }

  // repeated uint32 magic_prefix_name_id = 10;
  for (int i = 0; i < this->magic_prefix_name_id_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteUInt32ToArray(10, this->magic_prefix_name_id(i), target);
  }

  // repeated uint32 magic_suffix_name_id = 11;
  for (int i = 0; i < this->magic_suffix_name_id_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteUInt32ToArray(11, this->magic_suffix_name_id(i), target);
  }

  // optional bool broken = 12;
  if (has_broken()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(12, this->broken(), target);
  }

  // optional bool ethereal = 13;
  if (has_ethereal()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(13, this->ethereal(), target);
  }

  // optional bool socketed = 14;
  if (has_socketed()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(14, this->socketed(), target);
  }

  // optional bool throwable = 15;
  if (has_throwable()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(15, this->throwable(), target);
  }

  // optional bool durability = 16;
  if (has_durability()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(16, this->durability(), target);
  }

  // optional int32 max_durability = 17;
  if (has_max_durability()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(17, this->max_durability(), target);
  }

  // optional bool requires_strength = 18;
  if (has_requires_strength()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(18, this->requires_strength(), target);
  }

  // optional bool requires_dexterity = 19;
  if (has_requires_dexterity()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(19, this->requires_dexterity(), target);
  }

  // optional bool requires_level = 20;
  if (has_requires_level()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(20, this->requires_level(), target);
  }

  // optional int32 min_level_requirement = 21;
  if (has_min_level_requirement()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(21, this->min_level_requirement(), target);
  }

  // optional int32 strength_mod_required = 22;
  if (has_strength_mod_required()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(22, this->strength_mod_required(), target);
  }

  // optional int32 dexterity_mod_required = 23;
  if (has_dexterity_mod_required()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(23, this->dexterity_mod_required(), target);
  }

  // optional uint32 quantity = 24;
  if (has_quantity()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(24, this->quantity(), target);
  }

  // optional uint32 cost = 25;
  if (has_cost()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(25, this->cost(), target);
  }

  // optional int32 base_max_damage = 26;
  if (has_base_max_damage()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(26, this->base_max_damage(), target);
  }

  // optional int32 base_min_damage = 27;
  if (has_base_min_damage()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(27, this->base_min_damage(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.ItemDetails)
  return target;
}
