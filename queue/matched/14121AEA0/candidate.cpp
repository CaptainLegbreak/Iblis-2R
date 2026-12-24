// bgs::protocol::session::v1::GameSessionInfo::mutable_igr_id, as protoc wrote it in session_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_KEPT_GameSessionInfo_igr_id
#include "bgs/low/pb/client/session_types.pb.h"
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v1::IgrId::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  clear_has_type();
}

IBLIS_CTOR bgs::protocol::session::v1::IgrId::IgrId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.IgrId)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::IgrId::SharedDtor() {
  if (has_type()) {
    clear_type();
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::IgrId::~IgrId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.IgrId)
  SharedDtor();
}

// 0x000000014121AEA0
::bgs::protocol::session::v1::IgrId* bgs::protocol::session::v1::GameSessionInfo::mutable_igr_id() {
  set_has_igr_id();
  if (igr_id_ == NULL) igr_id_ = new ::bgs::protocol::session::v1::IgrId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.session.v1.GameSessionInfo.igr_id)
  return igr_id_;
}
