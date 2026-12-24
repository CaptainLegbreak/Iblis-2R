// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::mutable_segment_details, as protoc wrote it in game_player_activity_changed.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_PlayerActivityChanged_segment_details
#include "game_player_activity_changed.pb.h"
#include "game_player_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::SharedCtor() {
  _cached_size_ = 0;
  duration_ms_ = GOOGLE_ULONGLONG(0);
  idle_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::PlayerActivityChanged_SegmentDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged.SegmentDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::~PlayerActivityChanged_SegmentDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged.SegmentDetails)
  SharedDtor();
}

// 0x0000000140D69300
::Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails* Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::mutable_segment_details() {
  set_has_segment_details();
  if (segment_details_ == NULL) segment_details_ = new ::Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged.segment_details)
  return segment_details_;
}
