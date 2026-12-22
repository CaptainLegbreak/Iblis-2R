// bgs::protocol::session::v1::CreateSessionRequest::~CreateSessionRequest, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::session::v1::CreateSessionRequest::SharedDtor() {
  if (client_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete client_address_;
  }
  if (user_agent_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete user_agent_;
  }
  if (session_key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete session_key_;
  }
  if (mac_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete mac_address_;
  }
  if (auth_platform_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete auth_platform_;
  }
  if (this != default_instance_) {
    delete identity_;
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::CreateSessionRequest::~CreateSessionRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.CreateSessionRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::CreateSessionRequest::CreateSessionRequest() {}

// 0x00000001411B7640 thunk vdtor:bgs::protocol::session::v1::CreateSessionRequest
