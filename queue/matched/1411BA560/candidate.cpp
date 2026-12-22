// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::Clear, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BA560
void bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_benefactor_handle()) {
      if (benefactor_handle_ != NULL) benefactor_handle_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    include_billing_disabled_ = false;
    if (has_benefactor_uuid()) {
      if (benefactor_uuid_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        benefactor_uuid_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
