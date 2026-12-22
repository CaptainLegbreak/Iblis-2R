// Blizzard::Telemetry::Fenway::Client::Skill::Clear, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407597A0
void Blizzard::Telemetry::Fenway::Client::Skill::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    skill_type_ = 0;
    skill_level_ = GOOGLE_LONGLONG(0);
    if (has_skill_name()) {
      if (skill_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        skill_name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
