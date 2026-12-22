// bgs::protocol::channel::v2::RoleAssignment::Clear, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014119DE30
void bgs::protocol::channel::v2::RoleAssignment::Clear() {
  if (has_member_id()) {
    if (member_id_ != NULL) member_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
  }
  role_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
