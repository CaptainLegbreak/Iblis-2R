// Blizzard::Telemetry::LogMessageOptions::Clear, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407A97B0
void Blizzard::Telemetry::LogMessageOptions::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_grok()) {
      if (grok_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        grok_->clear();
      }
    }
    is_json_ = false;
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
