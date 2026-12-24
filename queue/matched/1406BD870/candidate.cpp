// Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::Clear, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001406BD870
void Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    fight_duration_ms_ = GOOGLE_ULONGLONG(0);
    if (has_boss_name()) {
      if (boss_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        boss_name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
