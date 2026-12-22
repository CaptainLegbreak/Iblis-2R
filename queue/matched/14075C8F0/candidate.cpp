// Blizzard::Telemetry::Fenway::Client::InventoryState::SerializeWithCachedSizes, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075C8F0
void Blizzard::Telemetry::Fenway::Client::InventoryState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.InventoryState)
  // repeated .Blizzard.Telemetry.Fenway.Client.Item items = 1;
  for (int i = 0; i < this->items_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->items(i), output);
  }

  // optional uint64 gold_carried = 2;
  if (has_gold_carried()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->gold_carried(), output);
  }

  // optional uint64 gold_bank = 3;
  if (has_gold_bank()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(3, this->gold_bank(), output);
  }

  // optional uint32 charm_count = 4;
  if (has_charm_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->charm_count(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.InventoryState)
}
