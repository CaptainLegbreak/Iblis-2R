// Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::New, as protoc wrote it in game_act_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::SharedCtor() {
  _cached_size_ = 0;
  session_duration_ms_ = GOOGLE_ULONGLONG(0);
  completed_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::ActUpdated_ActSessionDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ActUpdated.ActSessionDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::~ActUpdated_ActSessionDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ActUpdated.ActSessionDetails)
  SharedDtor();
}

// 0x0000000140726120
Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails* Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::New() const {
  return new ActUpdated_ActSessionDetails;
}
