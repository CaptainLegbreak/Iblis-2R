// bgs::protocol::presence::v1::UnsubscribeRequest::IsInitialized, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014121ECE0
bool bgs::protocol::presence::v1::UnsubscribeRequest::IsInitialized() const {
  if ((_has_bits_[0] & 0x00000002) != 0x00000002) return false;

  if (has_agent_id()) {
    if (!this->agent_id().IsInitialized()) return false;
  }
  if (has_entity_id()) {
    if (!this->entity_id().IsInitialized()) return false;
  }
  return true;
}
