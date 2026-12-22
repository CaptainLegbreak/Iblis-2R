// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::New, as protoc wrote it in game_player_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x0000000140D69CD0
Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails* Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::New() const {
  return new PlayerActivityChanged_SegmentDetails;
}
