// Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::Clear, as protoc wrote it in item_chronicle_added.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_chronicle_added.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140732180
void Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::Clear() {
  if (_has_bits_[0 / 32] & 15) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    entry_id_ = 0u;
    if (has_entry_type()) {
      if (entry_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        entry_type_->clear();
      }
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
