// Blizzard::Telemetry::Fenway::Client::ItemRepaired::Clear, as protoc wrote it in item_repaired.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_repaired.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073B640
void Blizzard::Telemetry::Fenway::Client::ItemRepaired::Clear() {
  if (_has_bits_[0 / 32] & 15) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_item_details()) {
      if (item_details_ != NULL) item_details_->::Blizzard::Telemetry::Fenway::Client::ItemDetails::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
    repair_cost_ = GOOGLE_ULONGLONG(0);
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
