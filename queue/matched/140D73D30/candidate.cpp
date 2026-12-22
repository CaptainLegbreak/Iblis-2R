// Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::Clear, as protoc wrote it in frontend_lobby_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_lobby_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D73D30
void Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    duration_spent_ms_ = GOOGLE_ULONGLONG(0);
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
