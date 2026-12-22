// Blizzard::Telemetry::Fenway::Client::ItemDetails::SerializeWithCachedSizes, as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140734380
void Blizzard::Telemetry::Fenway::Client::ItemDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.ItemDetails)
  // optional int32 modifier = 1;
  if (has_modifier()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(1, this->modifier(), output);
  }

  // optional int32 primary_type = 2;
  if (has_primary_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(2, this->primary_type(), output);
  }

  // repeated int32 secondary_types = 3;
  for (int i = 0; i < this->secondary_types_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      3, this->secondary_types(i), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails.Container container = 4;
  if (has_container()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      4, this->container(), output);
  }

  // optional uint32 equipped_slot = 5;
  if (has_equipped_slot()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->equipped_slot(), output);
  }

  // optional string code = 6;
  if (has_code()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->code(), output);
  }

  // optional uint32 rare_prefix_name_id = 7;
  if (has_rare_prefix_name_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(7, this->rare_prefix_name_id(), output);
  }

  // optional uint32 rare_suffix_name_id = 8;
  if (has_rare_suffix_name_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(8, this->rare_suffix_name_id(), output);
  }

  // optional uint32 bonus_prefix_name_id = 9;
  if (has_bonus_prefix_name_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(9, this->bonus_prefix_name_id(), output);
  }

  // repeated uint32 magic_prefix_name_id = 10;
  for (int i = 0; i < this->magic_prefix_name_id_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      10, this->magic_prefix_name_id(i), output);
  }

  // repeated uint32 magic_suffix_name_id = 11;
  for (int i = 0; i < this->magic_suffix_name_id_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      11, this->magic_suffix_name_id(i), output);
  }

  // optional bool broken = 12;
  if (has_broken()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(12, this->broken(), output);
  }

  // optional bool ethereal = 13;
  if (has_ethereal()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(13, this->ethereal(), output);
  }

  // optional bool socketed = 14;
  if (has_socketed()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(14, this->socketed(), output);
  }

  // optional bool throwable = 15;
  if (has_throwable()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(15, this->throwable(), output);
  }

  // optional bool durability = 16;
  if (has_durability()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(16, this->durability(), output);
  }

  // optional int32 max_durability = 17;
  if (has_max_durability()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(17, this->max_durability(), output);
  }

  // optional bool requires_strength = 18;
  if (has_requires_strength()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(18, this->requires_strength(), output);
  }

  // optional bool requires_dexterity = 19;
  if (has_requires_dexterity()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(19, this->requires_dexterity(), output);
  }

  // optional bool requires_level = 20;
  if (has_requires_level()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(20, this->requires_level(), output);
  }

  // optional int32 min_level_requirement = 21;
  if (has_min_level_requirement()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(21, this->min_level_requirement(), output);
  }

  // optional int32 strength_mod_required = 22;
  if (has_strength_mod_required()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(22, this->strength_mod_required(), output);
  }

  // optional int32 dexterity_mod_required = 23;
  if (has_dexterity_mod_required()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(23, this->dexterity_mod_required(), output);
  }

  // optional uint32 quantity = 24;
  if (has_quantity()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(24, this->quantity(), output);
  }

  // optional uint32 cost = 25;
  if (has_cost()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(25, this->cost(), output);
  }

  // optional int32 base_max_damage = 26;
  if (has_base_max_damage()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(26, this->base_max_damage(), output);
  }

  // optional int32 base_min_damage = 27;
  if (has_base_min_damage()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(27, this->base_min_damage(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.ItemDetails)
}
