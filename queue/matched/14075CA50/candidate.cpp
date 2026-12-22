// Blizzard::Telemetry::Fenway::Client::InventoryState::SerializeWithCachedSizesToArray, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_inventory_state.ltcg.h"

// 0x000000014075CA50
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::InventoryState::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.InventoryState)
  // repeated .Blizzard.Telemetry.Fenway.Client.Item items = 1;
  for (int i = 0; i < this->items_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->items(i), target);
  }

  // optional uint64 gold_carried = 2;
  if (has_gold_carried()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->gold_carried(), target);
  }

  // optional uint64 gold_bank = 3;
  if (has_gold_bank()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->gold_bank(), target);
  }

  // optional uint32 charm_count = 4;
  if (has_charm_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->charm_count(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.InventoryState)
  return target;
}
