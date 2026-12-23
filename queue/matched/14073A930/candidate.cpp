// Blizzard::Telemetry::Fenway::Client::ItemBought::ByteSize, as protoc wrote it in item_bought.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "item_bought.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "item_bought.ltcg.h"

// 0x000000014073A930
int Blizzard::Telemetry::Fenway::Client::ItemBought::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const ItemBought* default_instance = default_instance_;
    // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
    if (has_user_data()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (user_data_ != NULL ? *user_data_ : *default_instance->user_data_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails item_details = 2;
    if (has_item_details()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (item_details_ != NULL ? *item_details_ : *default_instance->item_details_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
    if (has_game_context()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (game_context_ != NULL ? *game_context_ : *default_instance->game_context_));
    }

    // optional uint64 purchase_price = 4;
    if (has_purchase_price()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->purchase_price());
    }

    // optional bool gamble = 5;
    if (has_gamble()) {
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
