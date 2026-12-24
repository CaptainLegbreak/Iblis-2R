// Blizzard::Telemetry::Fenway::Client::ActUpdated::mutable_act_session_details, as protoc wrote it in game_act_updated.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ActUpdated_act_session_details
#include "game_act_updated.pb.h"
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

// 0x0000000140078720
::Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails* Blizzard::Telemetry::Fenway::Client::ActUpdated::mutable_act_session_details() {
  set_has_act_session_details();
  if (act_session_details_ == NULL) act_session_details_ = new ::Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.ActUpdated.act_session_details)
  return act_session_details_;
}
