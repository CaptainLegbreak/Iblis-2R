// bgs::protocol::account::v1::GameSessionUpdateInfo::Clear, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141183F80
void bgs::protocol::account::v1::GameSessionUpdateInfo::Clear() {
  if (has_cais()) {
    if (cais_ != NULL) cais_->::bgs::protocol::account::v1::CAIS::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
