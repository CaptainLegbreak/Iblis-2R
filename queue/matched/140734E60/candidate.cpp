// Blizzard::Telemetry::Fenway::Client::ItemDetails::ByteSize, as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140734E60
int Blizzard::Telemetry::Fenway::Client::ItemDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32 modifier = 1;
    if (has_modifier()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->modifier());
    }

    // optional int32 primary_type = 2;
    if (has_primary_type()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->primary_type());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails.Container container = 4;
    if (has_container()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->container());
    }

    // optional uint32 equipped_slot = 5;
    if (has_equipped_slot()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->equipped_slot());
    }

    // optional string code = 6;
    if (has_code()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->code());
    }

    // optional uint32 rare_prefix_name_id = 7;
    if (has_rare_prefix_name_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->rare_prefix_name_id());
    }

    // optional uint32 rare_suffix_name_id = 8;
    if (has_rare_suffix_name_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->rare_suffix_name_id());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint32 bonus_prefix_name_id = 9;
    if (has_bonus_prefix_name_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->bonus_prefix_name_id());
    }

    // optional bool broken = 12;
    if (has_broken()) {
      total_size += 1 + 1;
    }

    // optional bool ethereal = 13;
    if (has_ethereal()) {
      total_size += 1 + 1;
    }

    // optional bool socketed = 14;
    if (has_socketed()) {
      total_size += 1 + 1;
    }

    // optional bool throwable = 15;
    if (has_throwable()) {
      total_size += 1 + 1;
    }

    // optional bool durability = 16;
    if (has_durability()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional int32 max_durability = 17;
    if (has_max_durability()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->max_durability());
    }

    // optional bool requires_strength = 18;
    if (has_requires_strength()) {
      total_size += 2 + 1;
    }

    // optional bool requires_dexterity = 19;
    if (has_requires_dexterity()) {
      total_size += 2 + 1;
    }

    // optional bool requires_level = 20;
    if (has_requires_level()) {
      total_size += 2 + 1;
    }

    // optional int32 min_level_requirement = 21;
    if (has_min_level_requirement()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->min_level_requirement());
    }

    // optional int32 strength_mod_required = 22;
    if (has_strength_mod_required()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->strength_mod_required());
    }

    // optional int32 dexterity_mod_required = 23;
    if (has_dexterity_mod_required()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->dexterity_mod_required());
    }

    // optional uint32 quantity = 24;
    if (has_quantity()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->quantity());
    }

  }
  if (_has_bits_[24 / 32] & (0xffu << (24 % 32))) {
    // optional uint32 cost = 25;
    if (has_cost()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->cost());
    }

    // optional int32 base_max_damage = 26;
    if (has_base_max_damage()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->base_max_damage());
    }

    // optional int32 base_min_damage = 27;
    if (has_base_min_damage()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->base_min_damage());
    }

  }
  // repeated int32 secondary_types = 3;
  {
    int data_size = 0;
    for (int i = 0; i < this->secondary_types_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::
        Int32Size(this->secondary_types(i));
    }
    total_size += 1 * this->secondary_types_size() + data_size;
  }

  // repeated uint32 magic_prefix_name_id = 10;
  {
    int data_size = 0;
    for (int i = 0; i < this->magic_prefix_name_id_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::
        UInt32Size(this->magic_prefix_name_id(i));
    }
    total_size += 1 * this->magic_prefix_name_id_size() + data_size;
  }

  // repeated uint32 magic_suffix_name_id = 11;
  {
    int data_size = 0;
    for (int i = 0; i < this->magic_suffix_name_id_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::
        UInt32Size(this->magic_suffix_name_id(i));
    }
    total_size += 1 * this->magic_suffix_name_id_size() + data_size;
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
