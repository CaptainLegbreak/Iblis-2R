// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::ByteSize, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "item_transmogrified.ltcg.h"

// 0x00000001407372F0
int Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const ItemTransmogrified* default_instance = default_instance_;
    // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
    if (has_user_data()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (user_data_ != NULL ? *user_data_ : *default_instance->user_data_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 2;
    if (has_game_context()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (game_context_ != NULL ? *game_context_ : *default_instance->game_context_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails output_item = 4;
    if (has_output_item()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (output_item_ != NULL ? *output_item_ : *default_instance->output_item_));
    }

  }
  // repeated .Blizzard.Telemetry.Fenway.Client.ItemDetails input_items = 3;
  total_size += 1 * this->input_items_size();
  for (int i = 0; i < this->input_items_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->input_items(i));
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
