// Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::ByteSize, as protoc wrote it in game_act_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_act_updated.ltcg.h"

// 0x0000000140726470
int Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 session_duration_ms = 1;
    if (has_session_duration_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->session_duration_ms());
    }

    // optional bool completed = 2;
    if (has_completed()) {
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
