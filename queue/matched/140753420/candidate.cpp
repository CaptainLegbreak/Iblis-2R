// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::Clear, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140753420
void Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<OnlineGameCreationSettings*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 63) {
    ZR_(max_number_of_players_, automatically_accept_party_invites_);
    if (has_difficulty()) {
      if (difficulty_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        difficulty_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
