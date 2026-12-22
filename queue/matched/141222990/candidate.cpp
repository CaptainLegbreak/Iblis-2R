// bgs::protocol::presence::v1::BatchUnsubscribeRequest::IsInitialized, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141222990
bool bgs::protocol::presence::v1::BatchUnsubscribeRequest::IsInitialized() const {

  if (has_agent_id()) {
    if (!this->agent_id().IsInitialized()) return false;
  }
  if (!::google::protobuf::internal::AllAreInitialized(this->entity_id())) return false;
  return true;
}
