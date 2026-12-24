// Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::Clear, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071A780
void Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::Clear() {
  opened_at_timestamp_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
