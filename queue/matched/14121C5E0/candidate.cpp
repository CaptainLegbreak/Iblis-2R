// bgs::protocol::presence::v1::UpdateRequest::mutable_agent_id, as protoc wrote it in presence_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_UpdateRequest_agent_id
#include "bgs/low/pb/client/presence_service.pb.h"
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::EntityId::SharedCtor() {
  _cached_size_ = 0;
  high_ = GOOGLE_ULONGLONG(0);
  low_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::EntityId::EntityId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.EntityId)
}

IBLIS_SHDTOR void bgs::protocol::EntityId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EntityId::~EntityId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EntityId)
  SharedDtor();
}

// 0x000000014121C5E0
::bgs::protocol::EntityId* bgs::protocol::presence::v1::UpdateRequest::mutable_agent_id() {
  set_has_agent_id();
  if (agent_id_ == NULL) agent_id_ = new ::bgs::protocol::EntityId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.presence.v1.UpdateRequest.agent_id)
  return agent_id_;
}
