// Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::ByteSize, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072FF10
int Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int64 total_gold_lost = 1;
    if (has_total_gold_lost()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int64Size(
          this->total_gold_lost());
    }

    // optional int64 experience_lost = 2;
    if (has_experience_lost()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int64Size(
          this->experience_lost());
    }

    // optional bool permanent = 3;
    if (has_permanent()) {
      total_size += 1 + 1;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
