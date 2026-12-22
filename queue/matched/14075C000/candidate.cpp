// Blizzard::Telemetry::Fenway::Client::Item::ByteSize, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075C000
int Blizzard::Telemetry::Fenway::Client::Item::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->id());
    }

    // optional string item_code = 2;
    if (has_item_code()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->item_code());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.Item.Quality quality = 3;
    if (has_quality()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->quality());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.Item.Container container = 4;
    if (has_container()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->container());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.Item.EquippedSlot equipped_slot = 5;
    if (has_equipped_slot()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->equipped_slot());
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
