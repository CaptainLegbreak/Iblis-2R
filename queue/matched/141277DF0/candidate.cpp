// bgs::protocol::connection::v1::EchoRequest::Clear, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141277DF0
void bgs::protocol::connection::v1::EchoRequest::Clear() {
  if (_has_bits_[0 / 32] & 31) {
    time_ = GOOGLE_ULONGLONG(0);
    network_only_ = false;
    if (has_payload()) {
      if (payload_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        payload_->clear();
      }
    }
    if (has_forward()) {
      if (forward_ != NULL) forward_->::bgs::protocol::ProcessId::Clear();
    }
    if (has_forward_client_id()) {
      if (forward_client_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        forward_client_id_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
