// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::Clear, as protoc wrote it in game_player_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D69D40
void Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<PlayerActivityChanged_SegmentDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  ZR_(duration_ms_, idle_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
