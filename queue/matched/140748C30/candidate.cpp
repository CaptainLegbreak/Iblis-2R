// Blizzard::Telemetry::Fenway::Client::UserData::~UserData, as protoc wrote it in common_user_data.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_user_data.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::UserData::SharedDtor() {
  if (account_region_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete account_region_;
  }
  if (country_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete country_;
  }
  if (platform_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete platform_name_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::UserData::~UserData() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.UserData)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::UserData::UserData() {}

// 0x0000000140748C30 thunk vdtor:Blizzard::Telemetry::Fenway::Client::UserData
