// Blizzard::Telemetry::Fenway::Client::Item::SerializeWithCachedSizes, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075BDC0
void Blizzard::Telemetry::Fenway::Client::Item::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.Item)
  // optional uint32 id = 1;
  if (has_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->id(), output);
  }

  // optional string item_code = 2;
  if (has_item_code()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->item_code(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.Item.Quality quality = 3;
  if (has_quality()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      3, this->quality(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.Item.Container container = 4;
  if (has_container()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      4, this->container(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.Item.EquippedSlot equipped_slot = 5;
  if (has_equipped_slot()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      5, this->equipped_slot(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.Item)
}
