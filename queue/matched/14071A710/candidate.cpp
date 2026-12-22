// Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::New, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::SharedCtor() {
  _cached_size_ = 0;
  opened_at_timestamp_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::GameClientOpened_OpeningContext()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::~GameClientOpened_OpeningContext() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext)
  SharedDtor();
}

// 0x000000014071A710
Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext* Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::New() const {
  return new GameClientOpened_OpeningContext;
}
