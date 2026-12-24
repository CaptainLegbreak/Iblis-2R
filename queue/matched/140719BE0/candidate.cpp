// Blizzard::Telemetry::Fenway::Client::GameClientOpened::mutable_opening_context, as protoc wrote it in client_game_opened.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameClientOpened_opening_context
#include "client_game_opened.pb.h"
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

// 0x0000000140719BE0
::Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext* Blizzard::Telemetry::Fenway::Client::GameClientOpened::mutable_opening_context() {
  set_has_opening_context();
  if (opening_context_ == NULL) opening_context_ = new ::Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientOpened.opening_context)
  return opening_context_;
}
