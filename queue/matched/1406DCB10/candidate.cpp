// Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::Clear, as protoc wrote it in game_completed_respec.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_completed_respec.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001406DCB10
void Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::Clear() {
  if (has_respec_method()) {
    if (respec_method_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
      respec_method_->clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
