// bgs::protocol::account::v1::AccountInfo::~AccountInfo, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountInfo::SharedDtor() {
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (email_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete email_;
  }
  if (phone_number_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete phone_number_;
  }
  if (full_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete full_name_;
  }
  if (birthdate_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete birthdate_;
  }
  if (country_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete country_;
  }
  if (default_currency_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete default_currency_;
  }
  if (this != default_instance_) {
    delete privacy_setting_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountInfo::~AccountInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::AccountInfo::AccountInfo() {}

// 0x000000014118B330 thunk vdtor:bgs::protocol::account::v1::AccountInfo
