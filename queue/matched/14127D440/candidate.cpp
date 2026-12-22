// bgs::protocol::session::v2::client::RestoreOptions::~RestoreOptions, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::session::v2::client::RestoreOptions::SharedDtor() {
  if (client_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete client_address_;
  }
  if (mac_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete mac_address_;
  }
  if (platform_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete platform_;
  }
  if (locale_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete locale_;
  }
  if (user_agent_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete user_agent_;
  }
  if (auth_platform_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete auth_platform_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::RestoreOptions::~RestoreOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.RestoreOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v2::client::RestoreOptions::RestoreOptions() {}

// 0x000000014127D440 thunk vdtor:bgs::protocol::session::v2::client::RestoreOptions
