// Blizzard::Telemetry::Fenway::Client::Level::Clear, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073EF30
void Blizzard::Telemetry::Fenway::Client::Level::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    id_ = 0u;
    if (has_name()) {
      if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
