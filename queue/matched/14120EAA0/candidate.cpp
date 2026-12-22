// bgs::protocol::account::v1::ResolveAccountRequest::Clear, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014120EAA0
void bgs::protocol::account::v1::ResolveAccountRequest::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_ref()) {
      if (ref_ != NULL) ref_->::bgs::protocol::account::v1::AccountReference::Clear();
    }
    fetch_id_ = false;
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
