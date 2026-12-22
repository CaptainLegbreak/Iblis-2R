// bgs::protocol::session::v1::SessionOptions::Clear, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A0B70
void bgs::protocol::session::v1::SessionOptions::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    billing_ = true;
    presence_ = true;
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
