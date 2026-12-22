// bgs::protocol::account::v1::PlayScheduleRestriction::Clear, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411802D0
void bgs::protocol::account::v1::PlayScheduleRestriction::Clear() {
  if (has_timezone()) {
    if (timezone_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
      timezone_->clear();
    }
  }
  play_schedule_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
