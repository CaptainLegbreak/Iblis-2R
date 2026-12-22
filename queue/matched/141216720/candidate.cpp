// bgs::protocol::account::v1::GetAuthorizedDataRequest::Clear, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141216720
void bgs::protocol::account::v1::GetAuthorizedDataRequest::Clear() {
  if (_has_bits_[0 / 32] & 5) {
    if (has_entity_id()) {
      if (entity_id_ != NULL) entity_id_->::bgs::protocol::EntityId::Clear();
    }
    privileged_network_ = false;
  }
  tag_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
