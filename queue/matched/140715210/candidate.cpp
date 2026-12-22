// Blizzard::Telemetry::Fenway::Client::GameClientClosed::New, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GameClientClosed::SharedCtor() {
  _cached_size_ = 0;
  closing_context_ = NULL;
  user_data_ = NULL;
  cpu_details_ = NULL;
  gpu_details_ = NULL;
  memory_details_ = NULL;
  accessibility_settings_ = NULL;
  audio_settings_ = NULL;
  automap_settings_ = NULL;
  gameplay_settings_ = NULL;
  global_game_creation_settings_ = NULL;
  graphics_settings_ = NULL;
  online_game_creation_settings_ = NULL;
  ui_settings_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GameClientClosed::GameClientClosed()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GameClientClosed)
}

// 0x0000000140715210
Blizzard::Telemetry::Fenway::Client::GameClientClosed* Blizzard::Telemetry::Fenway::Client::GameClientClosed::New() const {
  return new GameClientClosed;
}
