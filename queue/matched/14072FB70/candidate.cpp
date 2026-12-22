// Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::Clear, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072FB70
void Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<PlayerDied_PlayerDeathDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  ZR_(total_gold_lost_, permanent_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
