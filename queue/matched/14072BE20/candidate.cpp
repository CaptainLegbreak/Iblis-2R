// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::New, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::SharedCtor() {
  _cached_size_ = 0;
  game_context_ = NULL;
  cpu_details_ = NULL;
  gpu_details_ = NULL;
  memory_details_ = NULL;
  loading_screen_duration_ms_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::LoadingScreenUpdated()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
}

// 0x000000014072BE20
Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated* Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::New() const {
  return new LoadingScreenUpdated;
}
